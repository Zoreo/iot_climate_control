#pragma once
#include <Arduino.h>
#define USE_SIMULATED_SENSOR 1

const char WIFI_SSID[] = "YOUR_WIFI_NAME";
const char WIFI_PASSWORD[] = "YOUR_WIFI_PASSWORD";

// Fallback access point created by the ESP32 if Wi-Fi is not configured or fails.
const char AP_SSID[] = "SmartClimate-IoT";
const char AP_PASSWORD[] = "12345678";

constexpr uint8_t PIN_TEMP = 4;       // DS18B20 DATA pin, GPIO4.
constexpr uint8_t PIN_ACTUATOR = 16;  // Optional relay IN / external LED / transistor input.
constexpr uint8_t PIN_STATUS_LED = 2; // Built-in LED mirrors actuator state for no-hardware demos.

constexpr bool RELAY_ACTIVE_LOW = false;

constexpr float DEFAULT_TARGET_DAY_C = 23.0;
constexpr float DEFAULT_TARGET_NIGHT_C = 20.0;
constexpr float HYST_C = 0.5;
constexpr float OVERHEAT_C = 35.0;

constexpr unsigned long READ_EVERY_MS = 2000;
constexpr unsigned long DAY_LENGTH_MS = 12UL * 60UL * 60UL * 1000UL;
constexpr unsigned long NIGHT_LENGTH_MS = 12UL * 60UL * 60UL * 1000UL;
constexpr unsigned long MIN_OFF_DAY_MS = 20UL * 1000UL;
constexpr unsigned long MIN_OFF_NIGHT_MS = 60UL * 1000UL;
