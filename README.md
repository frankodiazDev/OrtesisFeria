# Órtesis motorizada de codo — ESP32

Prototipo de órtesis de codo con servo (DS3240) controlado por una ESP32, con
dashboard en tiempo real de la máquina de estados.

## Contenido

| Carpeta / archivo | Qué es |
|---|---|
| `ortesis_Codo_VPrueba3_ESP32/` | Firmware de la órtesis (sketch de Arduino) |
| `ortesis_Codo_VPrueba3_ESP32/config.h` | **Todo lo ajustable**: ángulos, tiempos, series, pines, WiFi |
| `ortesis_Codo_VPrueba3_ESP32/dashboard.html` | Dashboard (abrir en Chrome o Edge) |
| `servo_prueba_esp32/` | Sketch para probar el servo solo |

## Hardware

| Función | GPIO |
|---|---|
| Botón INICIO (a GND) | 25 |
| Pulsador EMERGENCIA (a GND) | 26 |
| Botón DETENER (a GND) | 27 |
| Señal del servo | 18 |

- Servo alimentado desde un buck a 6,3–6,5 V. **No** alimentar la ESP32 con 12 V.
- GND de la ESP32, del buck y del servo unidos.
- Esta versión no tiene feedback de posición: el ángulo mostrado es el
  **mandado** al servo, no el medido.

## Compilar y cargar

Placa: **ESP32 Dev Module** (paquete `esp32` de Espressif, core 2.x o 3.x).
No usa librerías externas (el PWM del servo es LEDC del core).

**Con Arduino IDE:** abrir `ortesis_Codo_VPrueba3_ESP32/ortesis_Codo_VPrueba3_ESP32.ino`.

**Con VS Code + arduino-cli:** `Ctrl+Shift+P` → *Tasks: Run Task*:
- `Compilar órtesis`
- `Cargar órtesis` (pide el puerto, por ejemplo `COM3`)
- `Monitor serie`

Requiere [arduino-cli](https://arduino.github.io/arduino-cli/) en el PATH y el
core instalado una vez:

```
arduino-cli config add board_manager.additional_urls https://raw.githubusercontent.com/espressif/arduino-esp32/gh-pages/package_esp32_index.json
arduino-cli core update-index
arduino-cli core install esp32:esp32
```

## Uso

Monitor serie a **115200** baudios. Comandos (Enter después de cada uno):

| Comando | Acción |
|---|---|
| `I` / `INICIO` | Empezar sesión (solo en ESPERA) |
| `E` / `EMERGENCIA` | Entrar a emergencia (servo suelto) |
| `S` / `SALIR` | Salir de emergencia (con el pulsador suelto) |

## Dashboard

- **USB:** abrir `dashboard.html` en Chrome o Edge → *Conectar USB*. Cerrar antes
  el monitor serie del IDE (el puerto no se comparte).
- **WiFi:** `#define USAR_WIFI 1` en `config.h`, cargar, conectarse a la red
  `Ortesis-Demo` y abrir `http://192.168.4.1`.
- **Simulación:** botón *Simulación*, funciona sin hardware.

Si se modifica `dashboard.html`, copiar su contenido a `dashboard_html.h`
(entre `R"DASH(` y `)DASH"`) para que la versión WiFi lo incluya.

## Seguridad

- El pulsador físico de emergencia es la protección principal.
- Sin feedback no se detecta un bloqueo del codo: solo personas del equipo
  deben usar la órtesis.
- Al encender o reiniciar (incluido al conectar el USB), el servo va directo a
  extensión.
