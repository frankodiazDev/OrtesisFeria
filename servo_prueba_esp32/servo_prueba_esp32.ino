/*
 * ============================================================
 * PRUEBA DE SERVO CON ESP32 (DS3240)
 * ============================================================
 * Sirve para separar problemas de alimentacion, señal y codigo.
 * Mueve el servo a VELOCIDAD MAXIMA (sin rampa), salvo el barrido.
 *
 * Placa: "ESP32 Dev Module". Monitor serie a 115200 baudios.
 *
 * CONEXIONES
 *   GPIO18 -> señal del servo (naranja)
 *   Servo rojo  -> OUT+ del buck (6,3-6,8 V)
 *   Servo marron -> OUT- del buck
 *   GND del ESP32 unido al GND del buck/servo (OBLIGATORIO)
 *
 * COMANDOS (escribir y Enter)
 *   90        ir a ese angulo de SERVO de golpe (sin rampa)
 *   b         barrido ida y vuelta entre ANG_MIN y ANG_MAX, 3 veces
 *   v5        barrido con 5 ms por grado (como DELAY_POR_GRADO)
 *   u1500     mandar un pulso exacto en microsegundos
 *   s         soltar (PWM 0 %, sin fuerza)
 *   ?         ayuda
 *
 * !! Si el servo esta montado en la ortesis, NO ampliar
 * !! ANG_MIN / ANG_MAX: 5-115 corresponde a codo 0-110.
 * ============================================================
 */

const int PIN_SERVO = 18;
const int PULSO_MIN = 500;     // us en angulo 0
const int PULSO_MAX = 2500;    // us en angulo 180
const int ANG_MIN   = 5;       // limites de prueba (angulo de servo)
const int ANG_MAX   = 115;
const int FRECUENCIA = 50;
const int RESOLUCION = 14;

const uint32_t PERIODO_US = 1000000UL / FRECUENCIA;
const uint32_t DUTY_TOTAL = 1UL << RESOLUCION;

int  anguloActual = 90;
bool conectado = false;

#if ESP_ARDUINO_VERSION_MAJOR < 3
const int CANAL = 0;
#endif

void escribirDuty(uint32_t d) {
#if ESP_ARDUINO_VERSION_MAJOR >= 3
  ledcWrite(PIN_SERVO, d);
#else
  ledcWrite(CANAL, d);
#endif
}

void mandarPulso(uint32_t us) {
  us = constrain(us, (uint32_t)PULSO_MIN, (uint32_t)PULSO_MAX);
  escribirDuty((uint32_t)((uint64_t)us * DUTY_TOTAL / PERIODO_US));
  conectado = true;
}

uint32_t anguloAPulso(int a) {
  return PULSO_MIN + (uint32_t)a * (PULSO_MAX - PULSO_MIN) / 180;
}

void irA(int a) {
  int pedido = a;
  a = constrain(a, ANG_MIN, ANG_MAX);
  if (a != pedido) {
    Serial.print(F("Recortado a limite: "));
    Serial.println(a);
  }
  anguloActual = a;
  mandarPulso(anguloAPulso(a));
  Serial.print(F("Angulo "));
  Serial.print(a);
  Serial.print(F("  pulso "));
  Serial.print(anguloAPulso(a));
  Serial.println(F(" us"));
}

void soltar() {
  escribirDuty(0);
  conectado = false;
  Serial.println(F("Servo SUELTO (PWM 0 %)"));
}

// Barrido grado a grado; mide cuanto tarda (lo que tarda el CODIGO;
// si el servo va mas lento que esto, el problema es de alimentacion)
void barrido(int msPorGrado) {
  Serial.print(F("Barrido "));
  Serial.print(ANG_MIN);
  Serial.print(F("-"));
  Serial.print(ANG_MAX);
  Serial.print(F(", "));
  Serial.print(msPorGrado);
  Serial.println(F(" ms/grado, 3 veces. Enviar cualquier tecla para cortar."));
  irA(ANG_MIN);
  delay(800);
  for (int vuelta = 0; vuelta < 3; vuelta++) {
    for (int dir = 0; dir < 2; dir++) {
      unsigned long t0 = millis();
      for (int i = 0; i <= ANG_MAX - ANG_MIN; i++) {
        int a = dir == 0 ? ANG_MIN + i : ANG_MAX - i;
        anguloActual = a;
        mandarPulso(anguloAPulso(a));
        delay(msPorGrado);
        if (Serial.available()) {
          while (Serial.available()) Serial.read();
          Serial.println(F("Barrido cortado."));
          return;
        }
      }
      Serial.print(dir == 0 ? F("  ida ") : F("  vuelta "));
      Serial.print(millis() - t0);
      Serial.println(F(" ms"));
      delay(300);
    }
  }
  Serial.println(F("Barrido terminado."));
}

void ayuda() {
  Serial.println(F(""));
  Serial.println(F("=== PRUEBA SERVO ESP32 ==="));
  Serial.print(F("Limites: "));
  Serial.print(ANG_MIN);
  Serial.print(F("-"));
  Serial.println(ANG_MAX);
  Serial.println(F("  <numero>  ir a ese angulo de golpe"));
  Serial.println(F("  b         barrido rapido (2 ms/grado)"));
  Serial.println(F("  v<ms>     barrido con esos ms por grado (ej: v10)"));
  Serial.println(F("  u<us>     pulso exacto (ej: u1500)"));
  Serial.println(F("  s         soltar"));
  Serial.println(F("PRUEBA DE FUERZA: ir a un angulo y empujar el brazo"));
  Serial.println(F("mientras se mide el voltaje en los cables del servo."));
}

void setup() {
  Serial.begin(115200);
  delay(300);
  pinMode(PIN_SERVO, OUTPUT);
  digitalWrite(PIN_SERVO, LOW);
#if ESP_ARDUINO_VERSION_MAJOR >= 3
  ledcAttach(PIN_SERVO, FRECUENCIA, RESOLUCION);
#else
  ledcSetup(CANAL, FRECUENCIA, RESOLUCION);
  ledcAttachPin(PIN_SERVO, CANAL);
#endif
  escribirDuty(0);   // arranca suelto: no se mueve hasta recibir un comando
  ayuda();
  Serial.println(F("Servo SUELTO hasta el primer comando."));
}

void loop() {
  if (!Serial.available()) return;
  String linea = Serial.readStringUntil('\n');
  linea.trim();
  linea.toLowerCase();
  if (linea.length() == 0) return;

  char c = linea.charAt(0);
  if (isDigit(c))                       irA(linea.toInt());
  else if (c == 'b' && linea.length() == 1) barrido(2);
  else if (c == 'v')                    barrido(constrain(linea.substring(1).toInt(), 1, 50));
  else if (c == 'u') {
    long us = linea.substring(1).toInt();
    long usMin = anguloAPulso(ANG_MIN), usMax = anguloAPulso(ANG_MAX);
    if (us < usMin || us > usMax) {
      Serial.print(F("Fuera de limites ("));
      Serial.print(usMin);
      Serial.print(F("-"));
      Serial.print(usMax);
      Serial.println(F(" us)"));
    } else {
      mandarPulso(us);
      Serial.print(F("Pulso "));
      Serial.print(us);
      Serial.println(F(" us"));
    }
  }
  else if (c == 's')                    soltar();
  else                                  ayuda();
}
