# Testing Plan

## Desktop test without ESP32

Steps:

1. Run `python tools/desktop_demo.py`.
2. Open `http://127.0.0.1:8080`.
3. Open `http://127.0.0.1:8080/api/status`.
4. Test AUTO, MANUAL ON, MANUAL OFF.
5. Change day and night targets.

Expected:

- Dashboard loads in a browser.
- JSON endpoint returns status.
- Temperature changes over time.
- Mode and target changes are reflected in the dashboard and API.

## Firmware build test

Steps:

1. Run `pio run`.

Expected:

- Firmware builds successfully for `esp32dev`.

## ESP32 hardware tests

## Test 1: Device boot

Expected:

- ESP32 starts without errors.
- Serial Monitor prints dashboard address.
- Actuator state is OFF at startup.

## Test 2: Remote dashboard

Expected:

- Phone/laptop can open the ESP32 dashboard.
- Dashboard updates every 2 seconds.
- Simulated temperature and actuator state are visible remotely.

## Test 3: Automatic mode

Steps:

1. Set mode to AUTO.
2. Set a target temperature above the measured temperature.
3. Observe actuator ON in the dashboard and, where supported, on the built-in LED.
4. Wait for the simulated temperature to rise above target + hysteresis, or adjust the target below the current simulated temperature.
5. Observe actuator OFF.

Expected:

- Output state follows the programmed control logic.
- Hysteresis prevents rapid switching.

## Test 4: Manual mode

Steps:

1. Press MANUAL ON.
2. Press MANUAL OFF.
3. Press AUTO.

Expected:

- MANUAL ON forces actuator ON.
- MANUAL OFF forces actuator OFF.
- AUTO returns control to automatic logic.

## Test 5: Target update

Steps:

1. Change day target from dashboard.
2. Change night target from dashboard.

Expected:

- New values appear in dashboard.
- Automatic control uses the changed values.

## Test 6: Sensor fail-safe

Only run this test with physical DS18B20 mode enabled.

Steps:

1. Set `USE_SIMULATED_SENSOR` to `0`.
2. Connect a DS18B20, then disconnect it during the test.
3. Wait for next reading.

Expected:

- System status becomes SENSOR_FAIL_SAFE.
- Temperature displays as error/null.
- Actuator turns OFF.

## Test 7: Overheat cutoff

Steps:

1. Reduce `OVERHEAT_C` temporarily in `src/SmartClimateController/Config.h`, for example to 25.0.
2. In simulated mode, wait until the simulated temperature rises above this value, or lower the cutoff below the current simulated temperature.

Expected:

- System status becomes OVERHEAT_CUTOFF.
- Actuator turns OFF.
