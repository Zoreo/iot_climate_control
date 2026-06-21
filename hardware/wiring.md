# Wiring

The default demo does not require external wiring. With `USE_SIMULATED_SENSOR` set to `1`, the ESP32 generates a simulated temperature value and mirrors actuator state on the built-in LED.

## DS18B20 temperature sensor

Use the DS18B20 with a 4.7 kΩ pull-up resistor only when switching to physical sensor mode.

```text
DS18B20 VDD  -> ESP32 3.3V
DS18B20 GND  -> ESP32 GND
DS18B20 DATA -> ESP32 GPIO4
4.7 kΩ resistor between DATA and 3.3V
```

For waterproof DS18B20 modules, wire colors are often:

```text
Red    -> 3.3V
Black  -> GND
Yellow -> DATA / GPIO4
```

Check the sensor documentation because colors may vary.

## Actuator output

For classroom demo, the safest actuator is an LED or low-voltage fan.

### LED demo

```text
ESP32 GPIO16 -> 220 Ω resistor -> LED anode
LED cathode  -> GND
```

### Relay module demo

```text
ESP32 GPIO16 -> relay IN
ESP32 3.3V/5V -> relay VCC, depending on module requirements
ESP32 GND -> relay GND
```

If the relay is active-low, change this in the code:

```cpp
constexpr bool RELAY_ACTIVE_LOW = true;
```

The setting is in `src/SmartClimateController/Config.h`.

## Important safety note

Do not connect mains-voltage heaters directly in a school prototype. Use LED/fan simulation, or use a professionally isolated low-voltage relay circuit.
