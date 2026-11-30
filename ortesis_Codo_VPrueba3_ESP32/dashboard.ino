// ============================================================
// DASHBOARD: estado en tiempo real (solo informa; no cambia la
//            logica de la ortesis)
// ============================================================
// Por USB: SOLO si el dashboard lo pidio (comando @1), cada
// PERIODO_ESTADO_MS y en cada cambio de estado se imprime una linea
// JSON que empieza con @, por ejemplo:
//   @{"e":"FLEXIONANDO","a":57.3,"s":1,"ns":2,"r":3,"nr":15,...}
// El dashboard (dashboard.html en Chrome/Edge) la lee por Web Serial.
// Sin @1 el monitor serie queda limpio. Se apaga con @0 o al reiniciar.
//
// Por WiFi (USAR_WIFI 1 en config.h): la ESP32 crea la red
// WIFI_NOMBRE y responde en http://192.168.4.1
//   /        pagina del dashboard
//   /estado  el mismo JSON (sin @)
//   /cmd?c=I | P | S | E   mismos comandos que el monitor serie
//   /config?l=series=3;reps=10   ajustes (o FERIA / NORMAL)
// ============================================================

unsigned long ultimoEstadoEnviado = 0;
bool estadoPendiente = false;
bool transmitirSerie = false;   // true despues de @1

void activarTransmision(bool activa) {
  transmitirSerie = activa;
  if (activa) estadoPendiente = true;   // mandar uno de inmediato
}

const char* nombreEstado(Estado e) {
  switch (e) {
    case ARRANQUE:             return "ARRANQUE";
    case ESPERA:               return "ESPERA";
    case FLEXIONANDO:          return "FLEXIONANDO";
    case PAUSA_FLEXION:        return "PAUSA_FLEXION";
    case EXTENDIENDO:          return "EXTENDIENDO";
    case PAUSA_EXTENSION:      return "PAUSA_EXTENSION";
    case VOLVIENDO_A_DESCANSO: return "VOLVIENDO_A_DESCANSO";
    case DESCANSO:             return "DESCANSO";
    case EMERGENCIA:           return "EMERGENCIA";
    case PAUSADO:              return "PAUSADO";
  }
  return "?";
}

// Cuanto deberia durar el estado actual (ms). 0 = sin limite.
unsigned long duracionEstadoMs() {
  switch (estado) {
    case FLEXIONANDO:
    case EXTENDIENDO:
    case VOLVIENDO_A_DESCANSO:
    case ARRANQUE:        return duracionMovimientoMs();
    case PAUSA_FLEXION:   return aj.pFlex;
    case PAUSA_EXTENSION: return aj.pExt;
    case DESCANSO:        return aj.descanso;
    default:              return 0;
  }
}

// Arma el JSON en buf. Devuelve la cantidad de caracteres.
int armarEstadoJson(char* buf, size_t largo) {
  unsigned long ahora = millis();
  return snprintf(buf, largo,
    "{\"e\":\"%s\",\"a\":%.1f,\"s\":%d,\"ns\":%d,\"r\":%d,\"nr\":%d,"
    "\"rs\":%d,\"sc\":%d,\"ses\":%d,\"te\":%lu,\"de\":%lu,\"tt\":%lu,"
    "\"c\":\"%s\",\"ex\":%d,\"fl\":%d,\"t\":%lu,"
    "\"pf\":%lu,\"pe\":%lu,\"pd\":%lu,\"mg\":%lu,\"md\":\"%s\","
    "\"lmin\":%d,\"lmax\":%d,\"cm\":\"%s\",\"cn\":%u,\"pp\":\"%s\",\"o\":%.1f,\"d\":%d,\"v\":\"%s\"}",
    nombreEstado(estado), codoMandadoActual(),
    serieActual, aj.series, repActual, aj.reps,
    repsSesion, sesionesCompletas, sesionActiva ? 1 : 0,
    ahora - inicioEstado, duracionEstadoMs(),
    sesionActiva ? (estado == PAUSADO ? inicioPausa : ahora) - inicioSesion : 0UL,
    causaEmergencia, aj.extension, aj.flexion, ahora,
    aj.pFlex, aj.pExt, aj.descanso, aj.msGrado, nombreModo(),
    ANGULO_MINIMO_SEGURO, ANGULO_MAXIMO_SEGURO, mensajeConfig, numeroMensajeConfig,
    estado == PAUSADO ? nombreEstado(estadoAntesPausa) : "",
    origenMovimiento(), destinoMovimiento(), VERSION_FIRMWARE);
}

void imprimirEstado() {
  char buf[640];
  armarEstadoJson(buf, sizeof(buf));
  Serial.print('@');
  Serial.println(buf);
  ultimoEstadoEnviado = millis();
  estadoPendiente = false;
}

// Pide enviar el estado en la proxima vuelta (se llama al cambiar
// de estado; se envia al final del loop para no mezclarlo con los
// mensajes de la transicion)
void enviarEstadoAhora() {
  estadoPendiente = true;
}

// ---------- WIFI (opcional) ----------
#if USAR_WIFI
#include <WiFi.h>
#include <WebServer.h>
#include "dashboard_html.h"

WebServer servidor(80);
volatile Comando comandoWeb = CMD_NINGUNO;

void paginaInicio() {
  servidor.send_P(200, "text/html; charset=utf-8", DASHBOARD_HTML);
}

void paginaEstado() {
  char buf[640];
  armarEstadoJson(buf, sizeof(buf));
  servidor.sendHeader("Cache-Control", "no-store");
  servidor.send(200, "application/json", buf);
}

void paginaConfig() {
  String l = servidor.arg("l");
  l.replace(" ", "");
  l.toUpperCase();
  if (l.length() == 0 || l.length() >= sizeof(lineaConfig) || !esLineaConfig(l.c_str())) {
    servidor.send(400, "text/plain", "ajuste no valido");
    return;
  }
  encolarConfig(l.c_str());
  comandoWeb = CMD_CONFIG;
  servidor.send(200, "text/plain", "ok");
}

void paginaComando() {
  String c = servidor.arg("c");
  c.toUpperCase();
  if      (c == "I") comandoWeb = CMD_INICIO;
  else if (c == "S") comandoWeb = CMD_SALIR;
  else if (c == "E") comandoWeb = CMD_EMERGENCIA;
  else if (c == "P") comandoWeb = CMD_PALANCA;
  else { servidor.send(400, "text/plain", "comando desconocido"); return; }
  Serial.print(F("Comando web: "));
  Serial.println(c);
  servidor.send(200, "text/plain", "ok");
}
#endif

void iniciarDashboard() {
#if USAR_WIFI
  WiFi.mode(WIFI_AP);
  if (WiFi.softAP(WIFI_NOMBRE, WIFI_CLAVE)) {
    servidor.on("/", paginaInicio);
    servidor.on("/estado", paginaEstado);
    servidor.on("/cmd", paginaComando);
    servidor.on("/config", paginaConfig);
    servidor.begin();
    Serial.print(F("WiFi: red "));
    Serial.print(F(WIFI_NOMBRE));
    Serial.print(F(" -> http://"));
    Serial.println(WiFi.softAPIP());
  } else {
    Serial.println(F("!! No se pudo crear la red WiFi (la ortesis sigue funcionando) !!"));
  }
#endif
}

// En cada vuelta del loop
void actualizarDashboard() {
#if USAR_WIFI
  servidor.handleClient();
#endif
  if (transmitirSerie &&
      (estadoPendiente || millis() - ultimoEstadoEnviado >= PERIODO_ESTADO_MS)) {
    imprimirEstado();
  }
}

// Comando recibido desde la pagina web (o CMD_NINGUNO)
Comando leerComandoDashboard() {
#if USAR_WIFI
  Comando c = comandoWeb;
  comandoWeb = CMD_NINGUNO;
  return c;
#else
  return CMD_NINGUNO;
#endif
}
