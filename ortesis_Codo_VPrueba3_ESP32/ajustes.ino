// ============================================================
// AJUSTES EN TIEMPO REAL
// ============================================================
// Se cambian desde el dashboard o el monitor serie, SOLO en ESPERA.
// Formato (una linea, pares separados por ';'):
//   series=3;reps=10;flexion=100;extension=5
//   pflex=0.5;pext=3;descanso=10;velocidad=8
// Unidades: angulos en grados, pausas y descanso en SEGUNDOS,
// velocidad en ms por grado (mas bajo = mas rapido).
// Otros comandos:
//   FERIA    valores normales con descanso de 10 s
//   NORMAL   valores de config.h
//   AJUSTES  muestra los ajustes actuales (en cualquier estado)
// Si un valor no es valido, NO se cambia nada.
// Los ajustes validos se guardan en la ESP32 y se recuperan al
// encender.
// ============================================================

#include <Preferences.h>

// Subir este numero descarta los ajustes guardados en la ESP32 (por
// ejemplo, al cambiar los valores normales de config.h).
// v2: extension normal pasa de 5 a 0 grados.
const uint8_t VERSION_AJUSTES = 2;

char lineaConfig[96];               // linea pendiente de aplicar
char mensajeConfig[96] = "";        // ultimo resultado (para el dashboard)
unsigned int numeroMensajeConfig = 0;

Ajustes ajustesNormales() {
  Ajustes a;
  a.series    = NUMERO_SERIES;
  a.reps      = NUMERO_REPETICIONES;
  a.extension = ANGULO_EXTENSION;
  a.flexion   = ANGULO_FLEXION;
  a.pFlex     = PAUSA_EN_FLEXION;
  a.pExt      = PAUSA_EN_EXTENSION;
  a.descanso  = PAUSA_ENTRE_SERIES;
  a.msGrado   = DELAY_POR_GRADO;
  return a;
}

Ajustes ajustesFeria() {
  Ajustes a = ajustesNormales();
  a.descanso = PAUSA_ENTRE_SERIES_FERIA;
  return a;
}

bool mismosAjustes(const Ajustes& x, const Ajustes& y) {
  return x.series == y.series && x.reps == y.reps &&
         x.extension == y.extension && x.flexion == y.flexion &&
         x.pFlex == y.pFlex && x.pExt == y.pExt &&
         x.descanso == y.descanso && x.msGrado == y.msGrado;
}

const char* nombreModo() {
  if (mismosAjustes(aj, ajustesFeria()))   return "FERIA";
  if (mismosAjustes(aj, ajustesNormales())) return "NORMAL";
  return "PERSONALIZADO";
}

unsigned long duracionSerieMs(const Ajustes& a) {
  return (2UL * (unsigned long)(a.flexion - a.extension) * a.msGrado
          + a.pFlex + a.pExt) * (unsigned long)a.reps;
}

unsigned long duracionSesionMs(const Ajustes& a) {
  return duracionSerieMs(a) * a.series + a.descanso * (a.series - 1);
}

// Devuelve "" si es valido, o el motivo (sin comillas: va al JSON)
const char* motivoInvalido(const Ajustes& a) {
  if (a.series < 1 || a.series > 10)            return "series debe estar entre 1 y 10";
  if (a.reps < 1 || a.reps > 50)                return "reps debe estar entre 1 y 50";
  if (a.extension < ANGULO_MINIMO_SEGURO)       return "extension bajo el limite de seguridad";
  if (a.flexion > ANGULO_MAXIMO_SEGURO)         return "flexion sobre el limite de seguridad";
  if (a.flexion - a.extension < 10)             return "flexion debe superar a extension en 10 grados o mas";
  if (a.pFlex > 30000 || a.pExt > 30000)        return "las pausas deben ser de 0 a 30 s";
  if (a.descanso < 1000 || a.descanso >= TIMEOUT_SERIE_MS) return "descanso fuera de rango";
  if (a.msGrado < 3 || a.msGrado > 50)          return "velocidad debe estar entre 3 y 50 ms por grado";
  unsigned long serie = duracionSerieMs(a);
  if (serie + serie / 10 >= TIMEOUT_SERIE_MS)   return "la serie duraria mas que el tiempo maximo (5 min)";
  return "";
}

// ---------- GUARDADO EN LA ESP32 ----------
void guardarAjustes() {
  Preferences p;
  if (!p.begin("ortesis", false)) return;
  p.putUChar("ver", VERSION_AJUSTES);
  p.putBytes("aj", &aj, sizeof(aj));
  p.end();
}

// Se llama en setup(): carga lo guardado si es valido
void cargarAjustes() {
  aj = MODO_FERIA ? ajustesFeria() : ajustesNormales();
  Preferences p;
  if (!p.begin("ortesis", true)) return;          // nunca se guardo nada
  Ajustes leido;
  bool ok = p.getUChar("ver", 0) == VERSION_AJUSTES &&
            p.getBytesLength("aj") == sizeof(leido) &&
            p.getBytes("aj", &leido, sizeof(leido)) == sizeof(leido);
  p.end();
  if (ok && motivoInvalido(leido)[0] == '\0') aj = leido;
}

// ---------- MENSAJES ----------
void fijarMensajeConfig(const char* texto) {
  snprintf(mensajeConfig, sizeof(mensajeConfig), "%s", texto);
  // va dentro de un JSON: sin comillas, barras ni caracteres de control
  for (char* c = mensajeConfig; *c; c++) {
    if (*c == '"' || *c == '\\' || (unsigned char)*c < 32) *c = '\'';
  }
  numeroMensajeConfig++;
  Serial.print(F("Ajustes: "));
  Serial.println(mensajeConfig);
}

void mostrarAjustes() {
  Serial.print(F("Firmware v" VERSION_FIRMWARE " | Ajustes ("));
  Serial.print(nombreModo());
  Serial.println(F("):"));
  Serial.print(F("  series="));      Serial.print(aj.series);
  Serial.print(F("  reps="));        Serial.println(aj.reps);
  Serial.print(F("  extension="));   Serial.print(aj.extension);
  Serial.print(F("  flexion="));     Serial.println(aj.flexion);
  Serial.print(F("  pflex="));       Serial.print(aj.pFlex / 1000.0, 1);
  Serial.print(F(" s  pext="));      Serial.print(aj.pExt / 1000.0, 1);
  Serial.print(F(" s  descanso="));  Serial.print(aj.descanso / 1000.0, 1);
  Serial.println(F(" s"));
  Serial.print(F("  velocidad="));   Serial.print(aj.msGrado);
  Serial.println(F(" ms/grado"));
  unsigned long seg = duracionSesionMs(aj) / 1000;
  Serial.print(F("  sesion aprox: "));
  Serial.print(seg / 60);
  Serial.print(F(" min "));
  Serial.print(seg % 60);
  Serial.println(F(" s"));
}

// ---------- LECTURA DE LA LINEA ----------
// La linea ya llega en MAYUSCULAS y sin espacios.
void encolarConfig(const char* linea) {
  snprintf(lineaConfig, sizeof(lineaConfig), "%s", linea);
}

bool esLineaConfig(const char* linea) {
  return strchr(linea, '=') != nullptr || !strcmp(linea, "FERIA") ||
         !strcmp(linea, "NORMAL") || !strcmp(linea, "AJUSTES");
}

// Lee un numero ("10", "0.5" o "0,5"). false si no es un numero.
bool leerNumero(const char* txt, float& valor) {
  char tmp[16];
  size_t n = strlen(txt);
  if (n == 0 || n >= sizeof(tmp)) return false;
  for (size_t i = 0; i <= n; i++) tmp[i] = (txt[i] == ',') ? '.' : txt[i];
  char* fin;
  valor = strtof(tmp, &fin);
  return *fin == '\0' && valor >= 0 && valor < 1000000;
}

// Aplica un par clave=valor sobre 'a'. Devuelve "" o el error.
const char* aplicarPar(Ajustes& a, char* par) {
  char* igual = strchr(par, '=');
  if (!igual) return "falta el signo =";
  *igual = '\0';
  const char* clave = par;
  float v;
  if (!leerNumero(igual + 1, v)) return "valor no numerico";
  if      (!strcmp(clave, "SERIES"))                                a.series    = (int)lroundf(v);
  else if (!strcmp(clave, "REPS") || !strcmp(clave, "REPETICIONES")) a.reps     = (int)lroundf(v);
  else if (!strcmp(clave, "FLEXION"))                               a.flexion   = (int)lroundf(v);
  else if (!strcmp(clave, "EXTENSION"))                             a.extension = (int)lroundf(v);
  else if (!strcmp(clave, "PFLEX"))                                 a.pFlex     = (unsigned long)lroundf(v * 1000);
  else if (!strcmp(clave, "PEXT"))                                  a.pExt      = (unsigned long)lroundf(v * 1000);
  else if (!strcmp(clave, "DESCANSO"))                              a.descanso  = (unsigned long)lroundf(v * 1000);
  else if (!strcmp(clave, "VELOCIDAD"))                             a.msGrado   = (unsigned long)lroundf(v);
  else return "clave desconocida";
  return "";
}

// Se llama desde el loop cuando llego CMD_CONFIG
void atenderConfig() {
  if (!strcmp(lineaConfig, "AJUSTES")) { mostrarAjustes(); return; }

  if (estado != ESPERA) {
    fijarMensajeConfig("solo se puede cambiar en ESPERA");
    return;
  }

  Ajustes nuevo;
  if      (!strcmp(lineaConfig, "FERIA"))  nuevo = ajustesFeria();
  else if (!strcmp(lineaConfig, "NORMAL")) nuevo = ajustesNormales();
  else {
    nuevo = aj;
    char copia[sizeof(lineaConfig)];
    snprintf(copia, sizeof(copia), "%s", lineaConfig);
    char* resto = copia;
    char* par;
    while ((par = strsep(&resto, ";")) != nullptr) {
      if (*par == '\0') continue;
      char nombre[24];
      snprintf(nombre, sizeof(nombre), "%s", par);
      char* ig = strchr(nombre, '=');
      if (ig) *ig = '\0';
      const char* error = aplicarPar(nuevo, par);
      if (error[0]) {
        char m[96];
        snprintf(m, sizeof(m), "%s: %s. No se cambio nada", nombre, error);
        fijarMensajeConfig(m);
        return;
      }
    }
  }

  const char* motivo = motivoInvalido(nuevo);
  if (motivo[0]) {
    char m[96];
    snprintf(m, sizeof(m), "%s. No se cambio nada", motivo);
    fijarMensajeConfig(m);
    return;
  }

  aj = nuevo;
  guardarAjustes();
  char m[96];
  snprintf(m, sizeof(m), "guardado (modo %s)", nombreModo());
  fijarMensajeConfig(m);
  mostrarAjustes();
  enviarEstadoAhora();
}
