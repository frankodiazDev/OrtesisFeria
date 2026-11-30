// ============================================================
// DEFINICIONES INTERNAS - no hace falta tocar este archivo.
// Lista de estados, conversion codo -> servo, duraciones
// calculadas y chequeos que impiden compilar una
// configuracion peligrosa.
// ============================================================
#pragma once
#include "config.h"

// ---------- VERSION ----------
// Version del firmware. Se muestra al arrancar, en el comando AJUSTES
// y en el dashboard. Subirla en cada cambio que se cargue en la ortesis.
#define VERSION_FIRMWARE "1.0.0"

// ---------- ESTADOS ----------
enum Estado {
  ARRANQUE,              // al encender: ir a la posicion inicial
  ESPERA,                // quieto, esperando una pulsacion de INICIO
  FLEXIONANDO,           // moviendo hacia ANGULO_FLEXION
  PAUSA_FLEXION,         // quieto con el codo doblado
  EXTENDIENDO,           // moviendo hacia ANGULO_EXTENSION
  PAUSA_EXTENSION,       // quieto con el codo estirado
  VOLVIENDO_A_DESCANSO,  // fin de serie: volver a extension
                         // (solo si INICIAR_CON_FLEXION = false)
  DESCANSO,              // quieto entre series
  EMERGENCIA,            // quieto; sale con el pulsador (pulsar y soltar) o el comando S
  PAUSADO                // sesion en pausa: servo quieto CON fuerza; INICIO o P reanuda
};

// Comandos recibidos por el monitor serie (ver comandos.ino)
enum Comando {
  CMD_NINGUNO,
  CMD_INICIO,       // I
  CMD_SALIR,        // S: salir de EMERGENCIA
  CMD_EMERGENCIA,   // E
  CMD_PALANCA,      // P: inicia / pausa / reanuda (igual que el boton INICIO)
  CMD_CONFIG        // clave=valor, FERIA, NORMAL, AJUSTES (ver ajustes.ino)
};

// Ajustes que se pueden cambiar en tiempo real (ver ajustes.ino)
struct Ajustes {
  int series;               // 1..10
  int reps;                 // 1..50 por serie
  int extension;            // angulo de codo estirado
  int flexion;              // angulo de codo doblado
  unsigned long pFlex;      // ms de pausa con el codo doblado
  unsigned long pExt;       // ms de pausa con el codo estirado
  unsigned long descanso;   // ms de descanso entre series
  unsigned long msGrado;    // ms por grado en promedio (velocidad)
};

// Tiempo que una entrada debe mantenerse estable para contar:
//   - boton INICIO suelto (para armarlo) y pulsado (para empezar)
//   - pulsacion para salir de EMERGENCIA
//   - pulsador suelto despues de salir (evita que el rebote
//     del contacto vuelva a activar la emergencia)
const unsigned long ANTIRREBOTE_MS = 50;

// ---------- CONVERSION CODO -> SERVO ----------
constexpr int codoAServo(int anguloCodo) {
  return SERVO_EN_EXTENSION + SENTIDO_FLEXION * anguloCodo;
}

// ---------- DURACION ESTIMADA ----------
// Una repeticion = ida + vuelta + las dos pausas
constexpr unsigned long DURACION_REP_MS =
    2UL * (unsigned long)(ANGULO_FLEXION - ANGULO_EXTENSION) * DELAY_POR_GRADO
    + PAUSA_EN_FLEXION + PAUSA_EN_EXTENSION;
constexpr unsigned long DURACION_SERIE_MS =
    DURACION_REP_MS * (unsigned long)NUMERO_REPETICIONES;
constexpr unsigned long DURACION_SESION_MS =
    DURACION_SERIE_MS * NUMERO_SERIES + PAUSA_ENTRE_SERIES * (NUMERO_SERIES - 1);

// ---------- CHEQUEOS EN COMPILACION ----------
static_assert(SENTIDO_FLEXION == 1 || SENTIDO_FLEXION == -1,
              "SENTIDO_FLEXION debe ser +1 o -1");
static_assert(ANGULO_MINIMO_SEGURO <= ANGULO_EXTENSION &&
              ANGULO_FLEXION <= ANGULO_MAXIMO_SEGURO,
              "Angulos de movimiento fuera de los limites de seguridad");
static_assert(codoAServo(ANGULO_MINIMO_SEGURO) >= 0 &&
              codoAServo(ANGULO_MINIMO_SEGURO) <= 180,
              "Limite minimo cae fuera del rango del servo (0-180)");
static_assert(codoAServo(ANGULO_MAXIMO_SEGURO) >= 0 &&
              codoAServo(ANGULO_MAXIMO_SEGURO) <= 180,
              "Limite maximo cae fuera del rango del servo (0-180)");
static_assert(NUMERO_SERIES >= 1 && NUMERO_REPETICIONES >= 1,
              "Debe haber al menos 1 serie y 1 repeticion");
// Margen de 10% para lo que tardan los mensajes por serial
static_assert(DURACION_SERIE_MS + DURACION_SERIE_MS / 10 < TIMEOUT_SERIE_MS,
              "Una serie dura mas que TIMEOUT_SERIE_MS: baja repeticiones/pausas o sube el timeout");
static_assert(PAUSA_ENTRE_SERIES < TIMEOUT_SERIE_MS,
              "PAUSA_ENTRE_SERIES debe ser menor que TIMEOUT_SERIE_MS");
static_assert(PAUSA_ENTRE_SERIES_FERIA >= 1000 && PAUSA_ENTRE_SERIES_FERIA < TIMEOUT_SERIE_MS,
              "PAUSA_ENTRE_SERIES_FERIA fuera de rango");
static_assert(ANGULO_FLEXION - ANGULO_EXTENSION >= 10,
              "Flexion y extension deben estar separadas al menos 10 grados");
static_assert(NUMERO_SERIES <= 10 && NUMERO_REPETICIONES <= 50 &&
              DELAY_POR_GRADO >= 3 && DELAY_POR_GRADO <= 50 &&
              PAUSA_EN_FLEXION <= 30000 && PAUSA_EN_EXTENSION <= 30000,
              "Valores normales fuera de los rangos que acepta el ajuste en tiempo real");

// ---------- CHEQUEOS DE PINES (ESP32 clasico) ----------
constexpr bool pinProhibido(int p) {
  return p == 0 || p == 1 || p == 2 || p == 3 || p == 5 ||
         (p >= 6 && p <= 12) || p == 15;
}
static_assert(!pinProhibido(PIN_INICIO) && !pinProhibido(PIN_EMERGENCIA) &&
              !pinProhibido(PIN_DETENER) && !pinProhibido(PIN_SERVO),
              "Pin de arranque, USB serie o flash: elegir otro GPIO");
static_assert(PIN_INICIO < 34 && PIN_EMERGENCIA < 34 && PIN_DETENER < 34,
              "GPIO 34-39 no tienen pull-up interna: no sirven para botones");
static_assert(PIN_SERVO < 34, "GPIO 34-39 son solo entrada: no sirven para el servo");

// ---------- PWM DEL SERVO ----------
constexpr unsigned long PERIODO_SERVO_US = 1000000UL / SERVO_FRECUENCIA_HZ;
constexpr uint32_t DUTY_MAXIMO = (1UL << SERVO_RESOLUCION_BITS) - 1;
static_assert(PULSO_MIN < PULSO_MAX && PULSO_MAX < (int)PERIODO_SERVO_US,
              "Pulsos del servo fuera del periodo PWM");

static_assert(PERIODO_ESTADO_MS >= 50, "PERIODO_ESTADO_MS muy corto: satura el puerto serie");
