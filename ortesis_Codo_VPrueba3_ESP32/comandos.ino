// ============================================================ v1.0.0
// COMANDOS POR MONITOR SERIE (115200 baudios)
// ============================================================v1.0.0
//   I  o  INICIO      empezar sesion        (en ESPERA) o reanudar (en PAUSADO)
//   P  o  PAUSA       palanca: inicia / pausa / reanuda (igual que el boton INICIO)
//   S  o  SALIR       salir de EMERGENCIA   (solo en EMERGENCIA y
//                                            con el pulsador SUELTO)
//   E  o  EMERGENCIA  entrar a EMERGENCIA   (en cualquier estado)
//   clave=valor;...   cambiar ajustes        (solo en ESPERA, ver ajustes.ino)
//   FERIA | NORMAL    cargar valores          (solo en ESPERA)
//   AJUSTES           ver los ajustes actuales
//   @1 | @0           el dashboard USB enciende/apaga el envio de estado
// No distingue mayusculas. Sirve con cualquier "ajuste de linea"
// del monitor: la linea se procesa al llegar \n o \r, o tras
// FIN_COMANDO_MS sin caracteres nuevos.
// Los botones fisicos siguen funcionando igual.
// ============================================================

const unsigned long FIN_COMANDO_MS = 100;
const int LARGO_COMANDO = 94;

char          bufferComando[LARGO_COMANDO + 1];
int           largoBuffer     = 0;
unsigned long ultimoCaracter  = 0;
bool          lineaDescartada = false;   // la linea se paso de largo

Comando interpretarComando() {
  bufferComando[largoBuffer] = '\0';
  for (int i = 0; i < largoBuffer; i++) bufferComando[i] = toupper(bufferComando[i]);

  Comando c = CMD_NINGUNO;
  if (lineaDescartada) {
    Serial.println(F("Comando muy largo: ignorado"));
  } else if (largoBuffer > 0) {
    if      (!strcmp(bufferComando, "I") || !strcmp(bufferComando, "INICIO"))     c = CMD_INICIO;
    else if (!strcmp(bufferComando, "S") || !strcmp(bufferComando, "SALIR"))      c = CMD_SALIR;
    else if (!strcmp(bufferComando, "E") || !strcmp(bufferComando, "EMERGENCIA")) c = CMD_EMERGENCIA;
    else if (!strcmp(bufferComando, "P") || !strcmp(bufferComando, "PAUSA"))      c = CMD_PALANCA;
    else if (!strcmp(bufferComando, "@1")) activarTransmision(true);
    else if (!strcmp(bufferComando, "@0")) activarTransmision(false);
    else if (esLineaConfig(bufferComando)) { encolarConfig(bufferComando); c = CMD_CONFIG; }
    else {
      Serial.print(F("Comando desconocido: "));
      Serial.println(bufferComando);
      mostrarComandos();
    }
  }
  largoBuffer     = 0;
  lineaDescartada = false;
  return c;
}

// Lee lo que haya llegado sin bloquear. Devuelve un comando
// completo como maximo por vuelta del loop.
Comando leerComando() {
  while (Serial.available() > 0) {
    char ch = Serial.read();
    ultimoCaracter = millis();
    if (ch == '\n' || ch == '\r') {
      if (largoBuffer > 0 || lineaDescartada) return interpretarComando();
      continue;                                 // \r\n: la segunda parte llega vacia
    }
    if (ch == ' ' || ch == '\t') continue;
    if (largoBuffer < LARGO_COMANDO) bufferComando[largoBuffer++] = ch;
    else                             lineaDescartada = true;
  }
  // Monitor en "Sin ajuste de linea": procesar tras una pausa
  if ((largoBuffer > 0 || lineaDescartada) && millis() - ultimoCaracter >= FIN_COMANDO_MS) {
    return interpretarComando();
  }
  return CMD_NINGUNO;
}

void mostrarComandos() {
  Serial.println(F("Comandos: I = inicio | P = inicio/pausa/reanudar | S = salir de emergencia | E = emergencia"));
  Serial.println(F("Ajustes (en ESPERA): series=2;reps=15;flexion=110;extension=5;"));
  Serial.println(F("  pflex=0.1;pext=5;descanso=10;velocidad=10  | FERIA | NORMAL | AJUSTES"));
}

// Respuesta cuando el comando no corresponde al estado actual
void mensajeComandoIgnorado(const char* motivo) {
  Serial.print(F("Comando ignorado: "));
  Serial.println(motivo);
}
