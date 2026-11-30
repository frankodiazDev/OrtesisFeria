// ============================================================
// MOVIMIENTO: PWM del servo (LEDC del ESP32) y avance continuo
//             (por tiempo, con arranque y frenado suaves)
// ============================================================
// En el ESP32 no se usa Servo.h. El PWM se genera con el periferico
// LEDC, con control total del primer pulso:
//   servoConectar(codo)  activa el PWM con el pulso de ESE angulo
//                        (nunca manda un pulso por defecto de 90°)
//   servoSoltar()        PWM al 0 %: señal fija en LOW, sin fuerza
//   escribirCodo(codo)   cambia el angulo mientras esta conectado
//
// Uso del avance:
//   iniciarMovimiento(destino);          // una vez, al entrar al estado
//   if (avanzarHaciaDestino()) { ... }   // en cada vuelta del loop
// ============================================================

int destinoActual;                  // angulo de codo al que se va
bool servoConectado = false;        // true = se estan generando pulsos

// ---------- PWM ----------
// Compatible con el core de Arduino-ESP32 3.x (ledcAttach) y 2.x (ledcSetup)
#if ESP_ARDUINO_VERSION_MAJOR < 3
const int CANAL_SERVO = 0;
#endif

// Angulo de servo 0-180 -> ancho de pulso, igual que Servo.h en el Uno
uint32_t servoAPulsoUs(int anguloServo) {
  anguloServo = constrain(anguloServo, 0, 180);
  return PULSO_MIN + (uint32_t)anguloServo * (PULSO_MAX - PULSO_MIN) / 180;
}

uint32_t pulsoADuty(uint32_t pulsoUs) {
  return (uint32_t)(((uint64_t)pulsoUs * (DUTY_MAXIMO + 1)) / PERIODO_SERVO_US);
}

void escribirDuty(uint32_t duty) {
#if ESP_ARDUINO_VERSION_MAJOR >= 3
  ledcWrite(PIN_SERVO, duty);
#else
  ledcWrite(CANAL_SERVO, duty);
#endif
}

// Prepara el pin con PWM al 0 % (sin pulsos). Se llama una vez en setup().
bool servoIniciarPwm() {
  pinMode(PIN_SERVO, OUTPUT);
  digitalWrite(PIN_SERVO, LOW);
#if ESP_ARDUINO_VERSION_MAJOR >= 3
  bool ok = ledcAttach(PIN_SERVO, SERVO_FRECUENCIA_HZ, SERVO_RESOLUCION_BITS);
#else
  bool ok = ledcSetup(CANAL_SERVO, SERVO_FRECUENCIA_HZ, SERVO_RESOLUCION_BITS) != 0;
  if (ok) ledcAttachPin(PIN_SERVO, CANAL_SERVO);
#endif
  escribirDuty(0);
  servoConectado = false;
  return ok;
}

// Empieza a mandar pulsos: el PRIMER pulso ya es el del angulo pedido
void servoConectar(int anguloCodo) {
  servoConectado = true;
  escribirCodo(anguloCodo);
}

// Servo SUELTO: PWM al 0 % (señal fija en LOW, sin pulsos).
// LEDC termina el periodo en curso y queda en LOW: no hay riesgo
// de dejar el pin en HIGH como con detach() de Servo.h.
void servoSoltar() {
  servoConectado = false;
  escribirDuty(0);
}

// Manda al servo un angulo de CODO (solo si esta conectado).
// Acepta fracciones de grado: el pulso se calcula en microsegundos
// y solo se reescribe si cambio el duty (evita escrituras de mas).
float codoMandado = 0;        // angulo de codo exacto del ultimo pulso
uint32_t ultimoDuty = 0xFFFFFFFF;

void escribirCodoExacto(float anguloCodo) {
  codoMandado = anguloCodo;
  if (!servoConectado) return;
  float servo = SERVO_EN_EXTENSION + SENTIDO_FLEXION * anguloCodo;
  servo = constrain(servo, 0.0f, 180.0f);
  float us = PULSO_MIN + servo * (PULSO_MAX - PULSO_MIN) / 180.0f;
  uint32_t duty = pulsoADuty((uint32_t)lroundf(us));
  if (duty == ultimoDuty) return;
  ultimoDuty = duty;
  escribirDuty(duty);
}

void escribirCodo(int anguloCodo) {
  ultimoDuty = 0xFFFFFFFF;       // forzar la escritura
  escribirCodoExacto(anguloCodo);
}

// ---------- AVANCE CONTINUO ----------
// Antes: 1 grado cada DELAY_POR_GRADO ms. Como el servo lee un pulso
// cada 20 ms, unos pulsos avanzaban 1° y otros 2°: micro tropezones.
// Ahora la posicion se calcula segun el TIEMPO transcurrido, con
// aceleracion y frenado suaves (curva "smoothstep"). Cada pulso
// que lee el servo trae la posicion correcta de ese instante.
// La duracion total es la misma de antes: grados x DELAY_POR_GRADO.
// La velocidad maxima, a mitad de camino, es 1,5 veces la media.
float         origenMov;
unsigned long inicioMov;
unsigned long duracionMov;

// Fija el destino, recortado a los limites de seguridad
void iniciarMovimiento(int destino) {
  if (destino < ANGULO_MINIMO_SEGURO) {
    destino = ANGULO_MINIMO_SEGURO;
    Serial.println(F(" [!] Limite min"));
  }
  if (destino > ANGULO_MAXIMO_SEGURO) {
    destino = ANGULO_MAXIMO_SEGURO;
    Serial.println(F(" [!] Limite max"));
  }
  destinoActual = destino;
  origenMov     = codoMandado;     // desde donde quedo realmente (puede ser fraccion)
  inicioMov     = millis();
  duracionMov   = (unsigned long)(fabsf(destino - origenMov) * aj.msGrado);
}

// Devuelve true cuando ya llego al destino. Llamar en cada vuelta.
bool avanzarHaciaDestino() {
  unsigned long t = millis() - inicioMov;
  if (duracionMov == 0 || t >= duracionMov) {
    if (codoMandado != destinoActual) escribirCodoExacto(destinoActual);
    posicionActual = destinoActual;
    return true;
  }
  float s = (float)t / duracionMov;          // 0..1
  float curva = s * s * (3.0f - 2.0f * s);   // arranque y frenado suaves
  float pos = origenMov + (destinoActual - origenMov) * curva;
  escribirCodoExacto(pos);
  posicionActual = (int)lroundf(pos);        // para mensajes y logica
  return false;
}

// Despues de una pausa: mismo destino, desde la posicion actual
void reanudarMovimiento() {
  iniciarMovimiento(destinoActual);
}

// ---------- PARA EL DASHBOARD ----------
float codoMandadoActual()            { return codoMandado; }
unsigned long duracionMovimientoMs() { return duracionMov; }
float origenMovimiento()             { return origenMov; }
int destinoMovimiento()              { return destinoActual; }
