# Architecture

## Block diagram

```text
+----------------------+      +-----------------------+      +----------------------+
| Temperature Input    | ---> | ESP32 IoT Controller  | ---> | Actuator Output      |
| Simulated / DS18B20  |      | Logic + Wi-Fi Server  |      | Built-in LED / Fan   |
+----------------------+      +-----------------------+      +----------------------+
                                      |
                                      v
                             +----------------+
                             | Web Dashboard  |
                             | Phone/Laptop   |
                             +----------------+
```

## Data flow

1. The ESP32 receives a temperature value from simulated input by default, or from a DS18B20 sensor when physical hardware is connected.
2. The ESP32 validates the reading.
3. The ESP32 decides whether the actuator should be ON or OFF.
4. The ESP32 updates the local output pin.
5. The ESP32 publishes the current state through a local web server.
6. A user checks the current state remotely from a browser.

## Source layout

```text
SmartClimateController.ino  setup/loop orchestration
Config.h                   Wi-Fi, pins, timing, thresholds
AppState.*                 shared state variables
Sensor.*                   simulated or DS18B20 temperature input
ClimateLogic.*             control mode, hysteresis, actuator, safety logic
Network.*                  Wi-Fi station mode and fallback access point
WebDashboard.*             HTTP handlers and JSON status endpoint
DashboardHtml.h            web dashboard markup
```

## Control logic

The automatic mode uses hysteresis:

```text
If temperature <= target - hysteresis:
    actuator ON

If temperature >= target + hysteresis:
    actuator OFF
```

This prevents rapid switching when the temperature is close to the target.

## Safety logic

```text
If physical sensor reading is invalid:
    actuator OFF
    status = SENSOR_FAIL_SAFE

If temperature >= overheat cutoff:
    actuator OFF
    status = OVERHEAT_CUTOFF
```

## Remote-check requirement

The remote-check requirement is satisfied by the ESP32 web dashboard and JSON API:

```text
GET /api/status
```

This endpoint exposes:

- current temperature
- sensor status
- current mode
- actuator state
- system status
- uptime
