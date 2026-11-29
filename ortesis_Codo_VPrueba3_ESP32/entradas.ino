// ============================================================
// ENTRADAS: botones INICIO, DETENER y EMERGENCIA
//           (INPUT_PULLUP, pulsado = LOW)
// ============================================================

// millis() sin el 0, que se usa como "no iniciado"
unsigned long ahoraNoCero() {
  unsigned long t = millis();
  return t == 0 ? 1 : t;
}

// ---------- BOTON INICIO ----------
bool          inicioArmado       = false;  // se vio suelto ANTIRREBOTE_MS seguidos
unsigned long inicioSueltoDesde  = 0;      // 0 = no esta suelto
unsigned long inicioPulsadoDesde = 0;      // 0 = no esta pulsado

bool inicioPresionado() {
  return digitalRead(PIN_INICIO) == LOW;
}

// Devuelve true UNA vez por pulsacion valida:
//   1. el boton estuvo suelto ANTIRREBOTE_MS seguidos (se arma)
//   2. luego se mantuvo pulsado ANTIRREBOTE_MS (cuenta y se desarma)
// Mantenerlo apretado no vuelve a contar hasta soltarlo.
// Hay que llamarla en cada vuelta del loop (en ESPERA) para que mida el tiempo.
bool inicioPulsacionValida() {
  if (!inicioPresionado()) {
    inicioPulsadoDesde = 0;
    if (inicioSueltoDesde == 0) inicioSueltoDesde = ahoraNoCero();
    else if (millis() - inicioSueltoDesde >= ANTIRREBOTE_MS) inicioArmado = true;
    return false;
  }
  inicioSueltoDesde = 0;
  if (!inicioArmado) return false;
  if (inicioPulsadoDesde == 0) { inicioPulsadoDesde = ahoraNoCero(); return false; }
  if (millis() - inicioPulsadoDesde < ANTIRREBOTE_MS) return false;
  inicioArmado       = false;   // consumida: hay que soltar para la proxima
  inicioPulsadoDesde = 0;
  return true;
}

// Se llama al entrar a ESPERA: exige soltar y volver a pulsar.
// Cubre: encender con INICIO apretado, fin de sesion y salida de EMERGENCIA.
void desarmarInicio() {
  inicioArmado       = false;
  inicioSueltoDesde  = 0;
  inicioPulsadoDesde = 0;
}

// ---------- BOTON DETENER ----------
// Lectura directa, sin antirrebote: apenas se lee pulsado, se detiene.
bool detenerPresionado() {
  return digitalRead(PIN_DETENER) == LOW;
}

// ---------- PULSADOR DE EMERGENCIA ----------
bool          pulsadorSoltado = false;  // ya se solto (estable) la pulsacion que activo la emergencia
unsigned long sueltoDesde     = 0;      // desde cuando esta suelto (0 = pulsado)
unsigned long pulsadorDesde   = 0;      // inicio de la segunda pulsacion (0 = no pulsado)
bool          ignorarRebote   = false;  // recien se salio de EMERGENCIA
unsigned long liberadaEn      = 0;      // cuando se salio de EMERGENCIA

// Entrar a EMERGENCIA: cuenta apenas se lee LOW, sin antirrebote.
// Excepcion: durante ANTIRREBOTE_MS despues de salir, se ignora,
// porque el contacto rebota al soltarlo.
bool emergenciaPresionada() {
  if (ignorarRebote) {
    if (millis() - liberadaEn < ANTIRREBOTE_MS) return false;
    ignorarRebote = false;
  }
  return digitalRead(PIN_EMERGENCIA) == LOW;
}

// Se llama al entrar a EMERGENCIA
void prepararSalidaEmergencia() {
  pulsadorSoltado = false;
  sueltoDesde     = 0;
  pulsadorDesde   = 0;
}

// Salir de EMERGENCIA en dos fases:
//   1. soltar la pulsacion que la activo (suelto ANTIRREBOTE_MS seguidos;
//      los rebotes del contacto al pulsar no cuentan como soltar)
//   2. pulsar de nuevo al menos ANTIRREBOTE_MS y soltar
// Devuelve true en el momento en que se suelta esa segunda pulsacion.
bool pulsadorLiberaEmergencia() {
  bool suelto = digitalRead(PIN_EMERGENCIA) == HIGH;

  // Fase 1
  if (!pulsadorSoltado) {
    if (!suelto)          { sueltoDesde = 0; return false; }
    if (sueltoDesde == 0) { sueltoDesde = ahoraNoCero(); return false; }
    if (millis() - sueltoDesde >= ANTIRREBOTE_MS) pulsadorSoltado = true;
    return false;
  }

  // Fase 2
  if (!suelto) {
    if (pulsadorDesde == 0) pulsadorDesde = ahoraNoCero();
    return false;
  }
  bool libera = pulsadorDesde != 0 && millis() - pulsadorDesde >= ANTIRREBOTE_MS;
  pulsadorDesde = 0;
  if (libera) {
    ignorarRebote = true;
    liberadaEn    = millis();
  }
  return libera;
}
