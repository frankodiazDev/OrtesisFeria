// ============================================================
// MENSAJES POR SERIAL (115200 baudios)
// ============================================================

void mostrarConfiguracion() {
  Serial.println(F(""));
  Serial.println(F("=== ORTESIS CODO VPrueba3 ESP32 ==="));
  Serial.println(F(""));
  mostrarComandos();

  Serial.print(F("Inicio: "));
  if (INICIAR_CON_FLEXION) Serial.println(F("FLEXION primero"));
  else                     Serial.println(F("EXTENSION primero"));

  Serial.print(F("Codo: "));
  Serial.print(ANGULO_EXTENSION);
  Serial.print(F("-"));
  Serial.print(ANGULO_FLEXION);
  Serial.print(F("  (servo "));
  Serial.print(codoAServo(ANGULO_EXTENSION));
  Serial.print(F("-"));
  Serial.print(codoAServo(ANGULO_FLEXION));
  Serial.println(F(")"));

  Serial.print(F("Ejercicio: "));
  Serial.print(NUMERO_SERIES);
  Serial.print(F(" series x "));
  Serial.print(NUMERO_REPETICIONES);
  Serial.println(F(" rep"));

  Serial.print(F("Pausas: F="));
  Serial.print(PAUSA_EN_FLEXION / 1000.0, 1);
  Serial.print(F("s E="));
  Serial.print(PAUSA_EN_EXTENSION / 1000.0, 1);
  Serial.print(F("s Desc="));
  Serial.print(PAUSA_ENTRE_SERIES / 1000.0, 1);
  Serial.println(F("s"));

  unsigned long totalSeg = DURACION_SESION_MS / 1000;
  Serial.print(F("Duracion aprox: "));
  Serial.print(totalSeg / 60);
  Serial.print(F(" min "));
  Serial.print(totalSeg % 60);
  Serial.println(F(" s"));

  Serial.println(F(""));
  Serial.println(F("PROTECCIONES ACTIVAS:"));
  Serial.println(F(" - Limites de angulo"));
  Serial.println(F(" - Boton DETENER (GPIO27)"));
  Serial.println(F(" - Pulsador emergencia (GPIO26)"));
  Serial.println(F(" - Timeout por serie"));
  Serial.println(F(" - Soft-start"));
  Serial.println(F(" - Sin feedback: NO detecta bloqueo"));
  Serial.println(F(""));
  Serial.println(F("!! ENCENDER BUCK !!"));
  Serial.println(F("INICIO (GPIO25) = iniciar"));
  Serial.println(F("DETENER (GPIO27) = detener"));
  Serial.println(F("Pulsador = emergencia"));
  Serial.println(F(""));
}

void mensajeSoftStart(int desde, int hasta) {
  Serial.print(F("Soft-start codo: "));
  Serial.print(desde);
  Serial.print(F(" -> "));
  Serial.println(hasta);
}

void mensajeSerie() {
  Serial.println(F(""));
  Serial.print(F("=== SERIE "));
  Serial.print(serieActual);
  Serial.print(F("/"));
  Serial.print(NUMERO_SERIES);
  Serial.println(F(" ==="));
}

void mensajeRepeticion() {
  Serial.print(F("Rep "));
  Serial.print(repActual);
  Serial.print(F("/"));
  Serial.println(NUMERO_REPETICIONES);
}

void mensajeDescanso() {
  Serial.print(F("--- Descanso "));
  Serial.print(PAUSA_ENTRE_SERIES / 1000);
  Serial.println(F(" s ---"));
}

void mensajeCompletado(unsigned long duracionMs) {
  Serial.println(F(""));
  Serial.println(F("*** COMPLETADO ***"));
  unsigned long seg = duracionMs / 1000;
  Serial.print(F("Tiempo: "));
  Serial.print(seg / 60);
  Serial.print(F(" min "));
  Serial.print(seg % 60);
  Serial.println(F(" s"));
  Serial.println(F("Pulse INICIO para otra sesion."));
  Serial.println(F(""));
}

void mensajeTimeout() {
  Serial.println(F(""));
  Serial.println(F("!! TIMEOUT SEGURIDAD !!"));
  Serial.println(F("Serie muy larga."));
}

void mensajeEmergencia() {
  Serial.println(F(""));
  Serial.println(F("!!!!!!!!!!!!!!!!!!!!!!"));
  Serial.println(F("!! PARADA EMERGENCIA !!"));
  Serial.println(F("!!!!!!!!!!!!!!!!!!!!!!"));
  Serial.println(F("Servo SUELTO (PWM 0%, sin fuerza)."));
  Serial.println(F("Pulse y suelte de nuevo"));
  Serial.println(F("el pulsador para salir,"));
  Serial.println(F("o envie S por el monitor."));
}

// Recordatorio cada 2 s mientras dura la emergencia
void avisoEmergenciaPeriodico() {
  static unsigned long ultimoMsg = 0;
  if (millis() - ultimoMsg > 2000) {
    Serial.println(F("!! EMERGENCIA - pulse y suelte, o envie S, para salir !!"));
    ultimoMsg = millis();
  }
}

void mensajeInicioPulsadoAlEncender() {
  Serial.println(F("INICIO pulsado al encender:"));
  Serial.println(F("suelte y pulse de nuevo para iniciar."));
}

void mensajeSesionDetenida(int angulo) {
  Serial.println(F(""));
  Serial.print(F("DETENER: sesion detenida en "));
  Serial.print(angulo);
  Serial.println(F(" grados"));
}

void mensajeDetenerPulsado() {
  Serial.println(F("Suelte DETENER antes de iniciar."));
}

void mensajeEmergenciaLiberada() {
  Serial.println(F(""));
  Serial.println(F("Emergencia liberada."));
  Serial.println(F("Pulse INICIO para iniciar."));
}

// ---------- SIN FEEDBACK ----------

void mensajeArranqueSinFeedback() {
  Serial.println(F("Sin feedback: el servo va directo a extension"));
  Serial.println(F("(sin rampa) desde donde este el codo."));
}

void mensajeReengancheSinFeedback(int angulo) {
  Serial.println(F("!! Sin feedback: el servo vuelve a"));
  Serial.print(F("   "));
  Serial.print(angulo);
  Serial.println(F(" grados y PUEDE SALTAR !!"));
}
