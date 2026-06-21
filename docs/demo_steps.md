# Demo Steps

Use this as a practical demonstration script.

## Option A: Desktop Demo Without ESP32

Use this path when no ESP32 board is available.

### 1. Start the local dashboard

Run:

```bash
python tools/desktop_demo.py
```

Expected output:

```text
Desktop demo running at http://127.0.0.1:8080
Status API: http://127.0.0.1:8080/api/status
Press Ctrl+C to stop.
```

### 2. Open the dashboard

Open this address in the browser:

```text
http://127.0.0.1:8080
```

### 3. Demonstrate remote state

Show:

- simulated temperature
- day/night period
- active target
- actuator ON/OFF
- AUTO / MANUAL ON / MANUAL OFF
- JSON endpoint at `/api/status`

### 4. Test controls

Use the buttons and target fields in the browser. The dashboard calls the same route names used by the ESP32 firmware:

```text
/api/status
/api/mode?value=auto|on|off
/api/set?day=23.5&night=20.0
```

## Option B: ESP32 Demo

Use this path when an ESP32 board is available.

## 1. Power the ESP32

Connect the ESP32 to USB power. The default firmware uses simulated temperature, so no external DS18B20 sensor is required for the basic demo.

## 2. Open Serial Monitor

Open Serial Monitor at 115200 baud.

Expected output:

```text
IoT Smart Climate Controller starting...
Wi-Fi AP mode started.
SSID: SmartClimate-IoT
Password: 12345678
Open dashboard: http://192.168.4.1
HTTP server started.
```

## 3. Connect to the ESP32 Wi-Fi network

From a phone or laptop, connect to:

```text
SSID: SmartClimate-IoT
Password: 12345678
```

## 4. Open the dashboard

Open this address in the browser:

```text
http://192.168.4.1
```

## 5. Show remote status

Point out that the page shows:

- Temperature
- Day/night period
- Active target
- Actuator ON/OFF
- Mode
- System status

## 6. Test automatic control

The dashboard uses a simulated temperature signal by default. Change the day target close to the displayed temperature and wait for the simulated value to move around the target.

The actuator state changes in the dashboard. On many ESP32 boards, the built-in LED also mirrors the actuator state.

## 7. Test manual mode

Press:

- MANUAL ON
- MANUAL OFF
- AUTO

Show that the output changes and the dashboard updates remotely.

If no external actuator is connected, use the dashboard actuator value and built-in LED as the visible output.

## 8. Test target update

Change day or night target value and press Save.

Show that the active target changes in the dashboard.

## 9. Optional physical sensor fail-safe test

This test only applies if `USE_SIMULATED_SENSOR` is changed to `0` and a DS18B20 is connected. Disconnect the DS18B20 sensor.

Expected result:

```text
Temperature: ERROR
System: SENSOR_FAIL_SAFE
Actuator: OFF
```
