// ============================================================
// CONFIGURACION - lo unico que se ajusta para cada paciente
// o al recalibrar. Todo en ANGULO DE CODO:
//   0°   = codo estirado (extension)
//   110° = codo doblado  (flexion)
//
// Angulos, series, repeticiones, pausas y velocidad se pueden
// cambiar EN TIEMPO REAL (dashboard o monitor serie) y quedan
// guardados en la ESP32. Los valores de este archivo son los
// "Valores normales". Los LIMITES DE SEGURIDAD no se cambian en
// tiempo real: solo aqui.
// ============================================================
#pragma once

// ---------- CALIBRACION MECANICA ----------
// Angulo del SERVO en el que quedo calzado el horn con el codo ESTIRADO
const int SERVO_EN_EXTENSION = 5;
// Cuanto cambia el servo cuando el codo FLEXIONA 1°
//   -1 = flexionar baja el angulo del servo (calibrado en 180)
//   +1 = flexionar sube el angulo del servo (calibrado en 0)
const int SENTIDO_FLEXION = 1;

// ---------- ORDEN DEL EJERCICIO ----------
// true  = cada repeticion empieza con FLEXION  (doblar primero)
// false = cada repeticion empieza con EXTENSION (estirar primero)
const bool INICIAR_CON_FLEXION = true;

// ---------- ANGULOS DEL MOVIMIENTO ----------
const int ANGULO_EXTENSION = 0;     // codo ESTIRADO (recto; servo en SERVO_EN_EXTENSION)
const int ANGULO_FLEXION   = 110;   // codo DOBLADO  <-- ajustar con goniometro

// ---------- LIMITES DE SEGURIDAD ----------
const int ANGULO_MINIMO_SEGURO = 0;    // no bajar de aqui
const int ANGULO_MAXIMO_SEGURO = 110;  // margen +5° sobre flexion

// ---------- SERIES Y REPETICIONES ----------
const int NUMERO_SERIES       = 2;
const int NUMERO_REPETICIONES = 15;    // por serie

// ---------- PAUSAS (ms) ----------
const unsigned long PAUSA_EN_FLEXION   = 100;    // codo DOBLADO
const unsigned long PAUSA_EN_EXTENSION = 5000;  // codo ESTIRADO
const unsigned long PAUSA_ENTRE_SERIES = 60000;  // descanso, codo ESTIRADO

// ---------- VELOCIDAD ----------
const unsigned long DELAY_POR_GRADO = 10;  // ms por grado EN PROMEDIO (105° = 1,05 s)

// ---------- MODO FERIA ----------
// Igual que los valores normales, pero con descanso corto entre
// series. 1 = al cargar el programa (o si no hay ajustes guardados)
// arranca en modo feria. 0 = arranca con los valores normales.
#define MODO_FERIA 1
const unsigned long PAUSA_ENTRE_SERIES_FERIA = 10000;   // 10 s

// ---------- TIEMPO MAXIMO POR SERIE (y por descanso) ----------
const unsigned long TIMEOUT_SERIE_MS = 300000;  // 5 min

// ---------- DASHBOARD ----------
// Cada cuanto se envia el estado (linea que empieza con @).
// Por USB solo se envia si el dashboard lo pide (comando @1), asi
// el monitor serie queda limpio. @0 lo apaga.
const unsigned long PERIODO_ESTADO_MS = 200;
// 1 = la ESP32 crea su propia red WiFi y entrega el dashboard en
//     http://192.168.4.1 (sirve para celular, sin WiFi de la feria)
// 0 = sin WiFi (el dashboard funciona igual por USB)
// Si el WiFi da problemas: poner 0 y volver a cargar.
#define USAR_WIFI 1
#define WIFI_NOMBRE "Ortesis-Demo"
#define WIFI_CLAVE  "ortesis2026"     // minimo 8 caracteres

// ---------- SERVO (PWM por LEDC del ESP32) ----------
const int PULSO_MIN = 500;    // us  (angulo de servo 0)
const int PULSO_MAX = 2500;   // us  (angulo de servo 180)
const int SERVO_FRECUENCIA_HZ = 50;     // periodo de 20 ms
const int SERVO_RESOLUCION_BITS = 14;   // ~1,2 us por paso; valido en ESP32, S2, S3 y C3

// ---------- PINES (ESP32 DevKit / WROOM-32, numeros de GPIO) ----------
// Pines evitados: 0, 2, 5, 12, 15 (arranque), 1 y 3 (USB serie),
// 6-11 (memoria flash), 34-39 como botones (no tienen pull-up interna).
//
// Todos los botones son pulsadores momentaneos entre el pin y GND
// (INPUT_PULLUP): pulsado = LOW, suelto = HIGH.
// Boton INICIO: pulsar (y mantener al menos 50 ms) = empezar sesion.
// Solo cuenta si antes estuvo suelto: mantenerlo apretado no
// encadena sesiones.
const int PIN_INICIO     = 25;
// Pulsador de emergencia.
// Pulsar = entrar a EMERGENCIA. Pulsar y soltar de nuevo = salir a ESPERA.
// Si no hay pulsador conectado, el pin lee HIGH y nunca hay emergencia.
const int PIN_EMERGENCIA = 26;
// Boton DETENER: pulsar = detener la sesion en el lugar y volver a ESPERA.
// OJO: si su cable se corta, el boton deja de funcionar sin aviso
// (la palanca de VPrueba2 si se detenia sola). La emergencia sigue activa.
const int PIN_DETENER    = 27;
const int PIN_SERVO      = 18;

