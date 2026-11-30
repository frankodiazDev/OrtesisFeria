/*
 * ============================================================
 * ORTESIS MOTORIZADA DE CODO - VPrueba3 ESP32 - v1.0.0 (VERSION_FIRMWARE en interno.h)
 * ============================================================
 * Misma logica que VPrueba3 (Arduino Uno), portada a ESP32:
 *  - Servo por LEDC propio en vez de Servo.h (el primer pulso es
 *      siempre el angulo pedido; nunca el 90° por defecto).
 *  - SIN cable de feedback: el programa no conoce la posicion real.
 *  - Pines reasignados a GPIO seguros del ESP32 (ver CONEXIONES).
 *  - Monitor serie a 115200 baudios.
 *  Placa: "ESP32 Dev Module". Core Arduino-ESP32 2.x o 3.x.
 *
 * Sin feedback se pierde:
 *  - Arranque con rampa: al encender el servo va DIRECTO a
 *      extension desde donde este el codo (puede saltar).
 *  - Deteccion de bloqueo y de cable suelto / buck apagado.
 *  - Reenganche sin salto al salir de EMERGENCIA.
 *
 * EMERGENCIA (por cualquier causa): el servo queda SUELTO
 *   (PWM al 0 %: señal en LOW, sin pulsos, no hace fuerza). El brazo puede caer por
 *   su peso. Al salir a ESPERA se vuelve a enganchar en la ULTIMA
 *   posicion mandada: si el brazo se movio, el servo SALTA hasta ahi.
 *
 * Variante de VPrueba2 que usa solo pulsadores (sin palanca):
 *  - Boton INICIO  (GPIO25): funciona como PALANCA
 *      en ESPERA inicia | en sesion pausa | en PAUSADO reanuda: una pulsacion empieza una sesion.
 *      Solo cuenta si el boton estuvo suelto antes; al encender
 *      con el boton apretado, al terminar una sesion o al salir
 *      de EMERGENCIA hay que soltarlo y pulsarlo de nuevo.
 *      Si DETENER esta apretado, INICIO no arranca.
 *  - Boton DETENER (GPIO27): detiene la sesion en el lugar y
 *      vuelve a ESPERA.
 *  - Pulsador EMERGENCIA (GPIO26): como VPrueba2, pero el servo queda suelto.
 *      pulsar = entrar a EMERGENCIA; pulsar y soltar de nuevo = salir
 *      a ESPERA (sin arrancar; luego hay que pulsar INICIO).
 *
 * El loop() nunca se bloquea: en cada vuelta revisa la seguridad
 * y despues hace UN paso del estado actual.
 *
 * ARCHIVOS (pestañas del IDE)
 *   ortesis_Codo_VPrueba3_ESP32.ino  este archivo: estados y secuencia
 *   config.h               parametros ajustables  <-- se edita aqui
 *   interno.h              lista de estados, calculos y chequeos
 *   movimiento.ino         PWM del servo (LEDC) y avance grado a grado
 *   ajustes.ino            ajustes en tiempo real (series, angulos, pausas...)
 *   comandos.ino           comandos por monitor serie (I, S, E, ajustes)
 *   dashboard.ino          estado en JSON para el dashboard (y WiFi opcional)
 *   dashboard_html.h       pagina del dashboard (se genera desde dashboard.html)
 *   entradas.ino           lectura de los tres botones
 *   mensajes.ino           todo lo que se imprime por serial
 *
 * ESTADOS
 *   ARRANQUE ------------> ESPERA            (llego a la posicion inicial)
 *   ESPERA --------------> FLEXIONANDO o     (pulsacion de INICIO)     
 *                          EXTENDIENDO
 *   FLEXIONANDO ---------> PAUSA_FLEXION     (llego a ANGULO_FLEXION)
 *   PAUSA_FLEXION -------> EXTENDIENDO o     (paso PAUSA_EN_FLEXION)
 *                          fin de repeticion
 *   EXTENDIENDO ---------> PAUSA_EXTENSION   (llego a ANGULO_EXTENSION)
 *   PAUSA_EXTENSION -----> fin de repeticion (paso PAUSA_EN_EXTENSION)
 *                          o FLEXIONANDO
 *   fin de repeticion ---> siguiente repeticion, o
 *                          VOLVIENDO_A_DESCANSO / DESCANSO (fin de serie), o
 *                          ESPERA (fin de sesion)
 *   VOLVIENDO_A_DESCANSO > DESCANSO          (llego a extension; solo pasa
 *                                             si INICIAR_CON_FLEXION = false)
 *   DESCANSO ------------> siguiente serie   (paso PAUSA_ENTRE_SERIES)
 *   en sesion -----------> PAUSADO           (INICIO o P)
 *   PAUSADO -------------> estado anterior   (INICIO o P; sigue donde iba)
 *   en sesion o PAUSADO -> ESPERA            (pulsacion de DETENER)
 *   cualquiera ----------> EMERGENCIA        (pulsador, comando E o timeout)
 *   EMERGENCIA ----------> ESPERA            (pulsar y soltar de nuevo, o S;
 *                                             re-engancha el servo)
 *
 * CONEXIONES
 *   GPIO25: boton INICIO a GND
 *   GPIO26: pulsador de emergencia a GND
 *   GPIO27: boton DETENER a GND
 *   GPIO18: señal del servo (3,3 V)
 *   Servo V+ (rojo): buck 6.5 V | Servo GND (marron): GND comun
 *   ESP32: 5 V por USB o por el pin 5V/VIN desde un buck a 5 V.
 *          !! NO conectar los 12 V de la fuente al ESP32 !!
 *   GND del ESP32, del buck y del servo unidos
 *
 * !! ENCENDER EL BUCK ANTES DE PULSAR INICIO !!
 * ============================================================
 */

#include "config.h"
#include "interno.h"

// ---------- VARIABLES GLOBALES ----------
Estado estado = ARRANQUE;

int posicionActual;            // angulo de codo MANDADO (no se mide el real)
Ajustes aj;                    // ajustes en uso (ver ajustes.ino)
int serieActual;               // 1 .. aj.series
int repActual;                 // 1 .. aj.reps

unsigned long inicioSesion;    // para informar el tiempo total
unsigned long inicioTramo;     // para el timeout (serie o descanso)
unsigned long inicioEstado;    // cuando se entro al estado actual

// Solo para el dashboard (no intervienen en la logica)
int repsSesion = 0;            // repeticiones completas en la sesion actual
int sesionesCompletas = 0;     // sesiones terminadas desde que se encendio

// Pausa (boton INICIO o comando P durante la sesion)
Estado estadoAntesPausa = ESPERA;   // a que estado se vuelve al reanudar
unsigned long transcurridoAlPausar = 0;  // ms que llevaba en ese estado
unsigned long inicioPausa = 0;
bool sesionActiva = false;     // entre INICIO y fin / DETENER / EMERGENCIA
const char* causaEmergencia = "";

// ============================================================
// SETUP
// ============================================================
void setup() {
  pinMode(PIN_INICIO, INPUT_PULLUP);
  pinMode(PIN_DETENER, INPUT_PULLUP);
  pinMode(PIN_EMERGENCIA, INPUT_PULLUP);
  Serial.setTxBufferSize(1024);   // el estado JSON no bloquea el loop
  Serial.begin(115200);
  delay(300);

  // PWM listo pero al 0 %: el servo no recibe pulsos todavia
  if (!servoIniciarPwm()) Serial.println(F("!! No se pudo iniciar el PWM del servo !!"));
  cargarAjustes();   // ultimos ajustes guardados, o los de config.h

  // Sin feedback no se sabe donde esta el codo: el primer pulso es
  // extension y el servo va directo ahi (sin rampa). Al menos no
  // pasa por 90°.
  posicionActual = aj.extension;
  mensajeArranqueSinFeedback();
  servoConectar(posicionActual);
  delay(800);

  iniciarDashboard();
  cambiarEstado(ARRANQUE);
}

// ============================================================
// LOOP: primero seguridad, despues un paso del estado actual
// ============================================================
void loop() {
  // ---------- 0. COMANDOS (serie o dashboard) ----------
  Comando cmd = leerComando();
  if (cmd == CMD_NINGUNO) cmd = leerComandoDashboard();
  // El boton INICIO es una palanca: igual que el comando P.
  // Se lee en cada vuelta para medir el antirrebote.
  if (inicioPulsacionValida() && cmd == CMD_NINGUNO) cmd = CMD_PALANCA;

  // ---------- 1. SEGURIDAD ----------
  if (estado != EMERGENCIA) {
    if (cmd == CMD_EMERGENCIA) {
      Serial.println(F("Comando E"));
      causaEmergencia = "comando";
      activarEmergencia();
    } else if (emergenciaPresionada()) {
      causaEmergencia = "pulsador";
      activarEmergencia();
    } else if (enSesion() && estado != PAUSADO &&
               millis() - inicioTramo > TIMEOUT_SERIE_MS) {
      mensajeTimeout();
      causaEmergencia = "timeout";
      activarEmergencia();
    } else if (enSesion() && detenerPresionado()) {
      detenerSesion();
    }
  } else if (cmd == CMD_EMERGENCIA) {
    mensajeComandoIgnorado("ya esta en EMERGENCIA");
  }
  if (cmd == CMD_CONFIG) atenderConfig();   // solo cambia algo en ESPERA

  // Palanca: en sesion pausa, en PAUSADO reanuda, en ESPERA inicia
  if (cmd == CMD_PALANCA) {
    if (estado == PAUSADO)  cmd = CMD_INICIO;           // reanudar
    else if (estado == ESPERA) cmd = CMD_INICIO;        // iniciar
    else if (enSesion())    { pausarSesion(); cmd = CMD_NINGUNO; }
    else { mensajeComandoIgnorado("la palanca no hace nada en este estado"); cmd = CMD_NINGUNO; }
  }
  if (cmd == CMD_INICIO && estado != ESPERA && estado != PAUSADO)
    mensajeComandoIgnorado("INICIO solo funciona en ESPERA o PAUSADO (para pausar: P o boton INICIO)");
  if (cmd == CMD_SALIR  && estado != EMERGENCIA) mensajeComandoIgnorado("no hay emergencia activa");

  // ---------- 2. ESTADO ACTUAL ----------
  switch (estado) {

    case ARRANQUE:
      if (avanzarHaciaDestino()) terminarArranque();
      break;

    case ESPERA:
      if (cmd == CMD_INICIO) {                    // boton INICIO, comando I o P
        if      (detenerPresionado()) mensajeDetenerPulsado();     // se descarta
        else                          empezarSesion();
      }
      break;

    case PAUSADO:
      if (cmd == CMD_INICIO) reanudarSesion();    // boton INICIO, comando I o P
      break;

    case FLEXIONANDO:
      if (avanzarHaciaDestino()) cambiarEstado(PAUSA_FLEXION);
      break;

    case PAUSA_FLEXION:
      if (millis() - inicioEstado >= aj.pFlex) {
        if (INICIAR_CON_FLEXION) cambiarEstado(EXTENDIENDO);
        else                     terminarRepeticion();
      }
      break;

    case EXTENDIENDO:
      if (avanzarHaciaDestino()) cambiarEstado(PAUSA_EXTENSION);
      break;

    case PAUSA_EXTENSION:
      if (millis() - inicioEstado >= aj.pExt) {
        if (INICIAR_CON_FLEXION) terminarRepeticion();
        else                     cambiarEstado(FLEXIONANDO);
      }
      break;

    case VOLVIENDO_A_DESCANSO:
      if (avanzarHaciaDestino()) cambiarEstado(DESCANSO);
      break;

    case DESCANSO:
      if (millis() - inicioEstado >= aj.descanso) {
        serieActual++;
        empezarSerie();
      }
      break;

    case EMERGENCIA:
      if (cmd == CMD_SALIR) {
        if (digitalRead(PIN_EMERGENCIA) == LOW) {
          mensajeComandoIgnorado("el pulsador de emergencia sigue apretado");
          break;
        }
        Serial.println(F("Comando S"));
        reengancharServo();
        mensajeEmergenciaLiberada();
        cambiarEstado(ESPERA);
      } else if (pulsadorLiberaEmergencia()) {
        reengancharServo();
        mensajeEmergenciaLiberada();
        cambiarEstado(ESPERA);
      } else {
        avisoEmergenciaPeriodico();
      }
      break;
  }

  // ---------- 3. DASHBOARD (solo informa) ----------
  actualizarDashboard();
}

// ============================================================
// CAMBIO DE ESTADO: lo que se hace UNA vez al entrar a cada uno
// ============================================================
void cambiarEstado(Estado nuevo) {
  estado = nuevo;
  inicioEstado = millis();
  if (nuevo == ESPERA || nuevo == EMERGENCIA) sesionActiva = false;
  enviarEstadoAhora();   // el dashboard ve cada transicion

  switch (nuevo) {
    case ARRANQUE: {
      int posInicial = INICIAR_CON_FLEXION ? aj.extension : aj.flexion;
      if (posInicial != posicionActual) mensajeSoftStart(posicionActual, posInicial);
      iniciarMovimiento(posInicial);
      break;
    }
    case ESPERA:
      desarmarInicio();   // exige soltar y volver a pulsar INICIO
      break;
    case FLEXIONANDO:
      Serial.println(F(" [1] Flexion"));
      iniciarMovimiento(aj.flexion);
      break;
    case PAUSA_FLEXION:
      Serial.print(F(" [P] Pausa flex"));
      Serial.println();
      break;
    case EXTENDIENDO:
      Serial.println(F(" [2] Extension"));
      iniciarMovimiento(aj.extension);
      break;
    case PAUSA_EXTENSION:
      Serial.print(F(" [P] Pausa ext"));
      Serial.println();
      break;
    case VOLVIENDO_A_DESCANSO:
      Serial.println(F(" [2] Extension (descanso)"));
      iniciarMovimiento(aj.extension);
      break;
    case DESCANSO:
      mensajeDescanso();
      break;
    case EMERGENCIA:
      prepararSalidaEmergencia();
      break;
    case PAUSADO:
      break;   // lo prepara pausarSesion()
  }
}

// ============================================================
// PAUSA: el servo se queda donde esta (CON fuerza). Los tiempos
// se congelan: al reanudar se sigue desde el mismo punto y el
// tiempo en pausa no cuenta para el timeout ni para la sesion.
// DETENER y EMERGENCIA siguen funcionando durante la pausa.
// ============================================================
void pausarSesion() {
  estadoAntesPausa     = estado;
  transcurridoAlPausar = millis() - inicioEstado;
  inicioPausa          = millis();
  mensajePausa(posicionActual);
  cambiarEstado(PAUSADO);
}

void reanudarSesion() {
  unsigned long enPausa = millis() - inicioPausa;
  inicioTramo  += enPausa;   // el timeout no cuenta la pausa
  inicioSesion += enPausa;   // el tiempo de sesion tampoco
  mensajeReanuda();
  estado = estadoAntesPausa;
  switch (estado) {
    case FLEXIONANDO:
    case EXTENDIENDO:
    case VOLVIENDO_A_DESCANSO:
      // sigue hacia el mismo destino desde donde quedo, con rampa suave
      inicioEstado = millis();
      reanudarMovimiento();
      break;
    default:
      // pausas y descanso: sigue contando desde donde iba
      inicioEstado = millis() - transcurridoAlPausar;
      break;
  }
  enviarEstadoAhora();
}

// ============================================================
// SECUENCIA DE LA SESION: sesion > series > repeticiones
// ============================================================
void terminarArranque() {
  if (posicionActual != aj.extension) Serial.println(F("Listo."));  // hubo soft-start
  mostrarConfiguracion();
  if (inicioPresionado()) mensajeInicioPulsadoAlEncender();
  cambiarEstado(ESPERA);
}

void empezarSesion() {
  inicioSesion = millis();
  repsSesion = 0;
  sesionActiva = true;
  causaEmergencia = "";
  Serial.println(F(""));
  Serial.println(F("*** INICIANDO ***"));
  serieActual = 1;
  empezarSerie();
}

void empezarSerie() {
  inicioTramo = millis();   // el timeout se reinicia en cada serie
  mensajeSerie();
  repActual = 1;
  empezarRepeticion();
}

void empezarRepeticion() {
  mensajeRepeticion();
  cambiarEstado(INICIAR_CON_FLEXION ? FLEXIONANDO : EXTENDIENDO);
}

void terminarRepeticion() {
  Serial.println(F(" OK"));
  repsSesion++;
  if (repActual < aj.reps) {
    repActual++;
    empezarRepeticion();
  } else if (serieActual < aj.series) {
    empezarDescanso();
  } else {
    terminarSesion();
  }
}

void empezarDescanso() {
  inicioTramo = millis();   // el descanso tiene su propio timeout
  // Se descansa con el codo ESTIRADO
  if (posicionActual != aj.extension) cambiarEstado(VOLVIENDO_A_DESCANSO);
  else                                    cambiarEstado(DESCANSO);
}

void terminarSesion() {
  mensajeCompletado(millis() - inicioSesion);
  sesionesCompletas++;
  cambiarEstado(ESPERA);
}

// DETENER pulsado durante la sesion: se queda donde esta
void detenerSesion() {
  mensajeSesionDetenida(posicionActual);
  cambiarEstado(ESPERA);
}

// ============================================================
// SEGURIDAD
// ============================================================
// true mientras se esta haciendo ejercicio o descanso
bool enSesion() {
  return estado != ARRANQUE && estado != ESPERA && estado != EMERGENCIA;
}

void activarEmergencia() {
  cambiarEstado(EMERGENCIA);
  soltarServo();
  mensajeEmergencia();
}

// Servo SUELTO: PWM al 0 % (señal fija en LOW, sin pulsos).
// Sin pulsos el servo no tiene posicion que seguir y no hace fuerza.
// En el ESP32 se hace con duty 0 del LEDC (ver movimiento.ino).
void soltarServo() {
  servoSoltar();
}

// Al salir de EMERGENCIA: el codo pudo moverse mientras estaba suelto.
// Se engancha en la ultima posicion mandada: si el brazo se movio
// mientras estaba suelto, el servo SALTA hasta ahi.
void reengancharServo() {
  mensajeReengancheSinFeedback(posicionActual);
  servoConectar(posicionActual);
}
