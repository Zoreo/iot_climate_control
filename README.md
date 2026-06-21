# IoT Smart Climate Controller

## Quick Presentation Version

This is a university coursework prototype of an ESP32-based IoT smart climate controller. The real hardware version is designed for an ESP32 with a DS18B20 temperature sensor and an actuator output such as an LED, relay module, or small low-voltage fan.

Because hardware may not be available during presentation, the project also includes a Python desktop demo. It runs the same dashboard/API idea locally with simulated temperature data.

Run the desktop demo:

```bash
python tools/desktop_demo.py
```

Open:

```text
http://127.0.0.1:8080
```

Status API:

```text
http://127.0.0.1:8080/api/status
```

Build the real ESP32 firmware:

```bash
pio run
```

Expected build result:

```text
[SUCCESS]
```

If real ESP32 hardware is available:

```bash
pio run --target upload
pio device monitor
```

Default ESP32 fallback access point:

```text
SSID: SmartClimate-IoT
Password: 12345678
Dashboard: http://192.168.4.1
Status API: http://192.168.4.1/api/status
```

## Full Project Description

A small ESP32-based IoT prototype for monitoring and controlling temperature in a home, office, or small enclosed environment.

The project is an IoT upgrade of a basic microcontroller thermostat. The original local version used a temperature sensor and relay to control a heater. This version adds Wi-Fi, a web dashboard, remote state checking, configurable targets, manual/automatic mode, and safety logic.

The default firmware configuration is a no-extra-hardware ESP32 demo: the ESP32 generates a simulated temperature signal and mirrors actuator state on the built-in LED. A real DS18B20 sensor and external LED/fan/relay can be connected later without changing the project structure.

If no ESP32 board is available, `tools/desktop_demo.py` provides a local browser-based demo of the same dashboard and API behavior.

## What the Prototype Does

- Reads temperature from a simulated sensor by default, or from a DS18B20 when connected.
- Controls an actuator state and mirrors it on the built-in LED; an external relay, LED, or small fan is optional.
- Uses hysteresis to avoid rapid ON/OFF switching.
- Supports day/night target temperatures.
- Supports automatic mode and manual ON/OFF mode.
- Turns the actuator OFF if a physical sensor fails.
- Turns the actuator OFF if temperature passes the overheat cutoff.
- Hosts a web dashboard on the ESP32.
- Exposes a JSON API endpoint for remote status checking.
- Includes a Python desktop demo for testing/presentation without hardware.

## Why This Qualifies as an IoT / Intelligent-Device Project

The ESP32 is the intelligent IoT device. It:

1. Collects data from a simulated or physical sensor.
2. Processes the data using programmed logic.
3. Controls an actuator state.
4. Provides remote monitoring over Wi-Fi.
5. Allows the user to check and change the device state remotely.

The Python demo is not the final embedded target. It is included only as a presentation/testing fallback when physical ESP32 hardware is unavailable.

## Hardware

Minimum ESP32 demo version:

| Component | Purpose |
|---|---|
| ESP32 development board | Main intelligent IoT controller, Wi-Fi access point, web server, and built-in LED actuator indicator |
| USB cable | Power and firmware upload |

Optional physical sensor/actuator version:

| Component | Purpose |
|---|---|
| ESP32 development board | Main intelligent IoT controller |
| DS18B20 temperature sensor | Temperature measurement |
| 4.7 kOhm resistor | Pull-up resistor for DS18B20 DATA line |
| LED + resistor or relay module | Actuator output |
| Breadboard and jumper wires | Wiring |

Desktop fallback demo:

| Component | Purpose |
|---|---|
| Computer with Python | Runs the local dashboard/API simulator |
| Browser | Opens the dashboard and JSON status endpoint |

Safer classroom demo:

- Use an LED or a small low-voltage fan instead of a real heater.
- The LED/fan represents the heater/cooling output.
- Do not connect mains-voltage heaters for this prototype.

## Wiring Summary

DS18B20, optional when `USE_SIMULATED_SENSOR` is set to `0`:

```text
DS18B20 VDD  -> ESP32 3.3V
DS18B20 GND  -> ESP32 GND
DS18B20 DATA -> ESP32 GPIO4
4.7 kOhm resistor between DATA and 3.3V
```

External actuator, optional because the built-in LED also mirrors actuator state:

```text
ESP32 GPIO16 -> relay IN / transistor input / LED resistor
ESP32 GND    -> common GND
```

## Software

The project is organized as a PlatformIO Arduino/ESP32 sketch:

```text
src/SmartClimateController/SmartClimateController.ino  Arduino setup/loop
src/SmartClimateController/Config.h                   pins, Wi-Fi, thresholds
src/SmartClimateController/AppState.*                 shared runtime state
src/SmartClimateController/Sensor.*                   simulated/DS18B20 sensor
src/SmartClimateController/ClimateLogic.*             thermostat control logic
src/SmartClimateController/WebDashboard.*             HTTP routes and JSON API
src/SmartClimateController/DashboardHtml.h            editable dashboard HTML
src/SmartClimateController/Network.*                  Wi-Fi station/AP startup
tools/desktop_demo.py                                 local Python dashboard/API demo
```

The firmware code stays compatible with the Arduino/ESP32 framework. PlatformIO is the recommended build tool for this folder.

## Required Libraries

PlatformIO installs these from `platformio.ini`:

- OneWire
- DallasTemperature

If using Arduino IDE manually, install the ESP32 board support and the same libraries from the Arduino Library Manager.

The desktop demo uses only Python standard library modules.

## Quick Start

### Desktop Demo Without ESP32

If no ESP32 board is available, run the local dashboard/API simulator:

```bash
python tools/desktop_demo.py
```

Expected output:

```text
Desktop demo running at http://127.0.0.1:8080
Status API: http://127.0.0.1:8080/api/status
Press Ctrl+C to stop.
```

Open:

```text
http://127.0.0.1:8080
```

Status endpoint:

```text
http://127.0.0.1:8080/api/status
```

This demonstrates the same remote dashboard, JSON status endpoint, simulated temperature, target changes, and AUTO/MANUAL modes on your computer.

### ESP32 Demo

1. Install PlatformIO.
2. Connect the ESP32 by USB.
3. Upload the firmware:

```bash
pio run --target upload
```

4. Open the serial monitor:

```bash
pio device monitor
```

5. If Wi-Fi credentials are not configured, the ESP32 creates its own access point:

```text
SSID: SmartClimate-IoT
Password: 12345678
Dashboard: http://192.168.4.1
```

6. Connect a phone/laptop to this Wi-Fi network and open the dashboard.
7. Use the dashboard buttons to show remote control. The built-in LED should follow the actuator state on many ESP32 development boards.

## Build Check

Build the firmware without uploading:

```bash
pio run
```

Expected result:

```text
========================= [SUCCESS] =========================
```

This proves the ESP32 firmware compiles even if hardware is not available for upload.

## Wi-Fi Setup

In `src/SmartClimateController/Config.h`, update:

```cpp
const char WIFI_SSID[] = "YOUR_WIFI_NAME";
const char WIFI_PASSWORD[] = "YOUR_WIFI_PASSWORD";
```

If these are left unchanged, the ESP32 will start in access point mode instead.

## Dashboard Functions

The dashboard shows:

- Current temperature
- Day/night period
- Active target temperature
- Actuator state
- Control mode
- System status

It also allows:

- AUTO mode
- MANUAL ON
- MANUAL OFF
- Day target update
- Night target update

## API

Status endpoint:

```text
GET /api/status
```

Desktop demo:

```text
http://127.0.0.1:8080/api/status
```

ESP32 access point:

```text
http://192.168.4.1/api/status
```

Example response:

```json
{
  "temperatureC": 23.45,
  "sensorOk": true,
  "period": "DAY",
  "mode": "AUTO",
  "targetDayC": 23.0,
  "targetNightC": 20.0,
  "activeTargetC": 23.0,
  "hysteresisC": 0.5,
  "overheatC": 35.0,
  "actuatorOn": false,
  "systemStatus": "OK",
  "uptimeSeconds": 120
}
```

Change mode:

```text
GET /api/mode?value=auto
GET /api/mode?value=on
GET /api/mode?value=off
```

Change targets:

```text
GET /api/set?day=23.5&night=20.0
```

Desktop examples:

```text
http://127.0.0.1:8080/api/mode?value=on
http://127.0.0.1:8080/api/set?day=23.5&night=20.0
```

ESP32 examples:

```text
http://192.168.4.1/api/mode?value=on
http://192.168.4.1/api/set?day=23.5&night=20.0
```

## Simulated and Real Sensor Modes

The firmware defaults to simulated sensor mode so it can be demonstrated with only an ESP32 board:

```cpp
#define USE_SIMULATED_SENSOR 1
```

To use a physical DS18B20 sensor, connect the wiring shown above and change this in `src/SmartClimateController/Config.h`:

```cpp
#define USE_SIMULATED_SENSOR 0
```

In simulated mode, the ESP32 generates a moving temperature value so automatic mode, target changes, remote status, and manual control can still be demonstrated.

## Safety Note

This prototype should not be connected directly to mains voltage or a real heater unless proper electrical safety measures are used. For demonstration, an LED or low-voltage fan is enough.
