#include "Sensor.h"

#include <Arduino.h>
#include <math.h>

#include "Config.h"

#if !USE_SIMULATED_SENSOR
#include <DallasTemperature.h>
#include <OneWire.h>

OneWire oneWire(PIN_TEMP);
DallasTemperature sensors(&oneWire);
#endif

void setupSensor() {
#if !USE_SIMULATED_SENSOR
  sensors.begin();
#endif
}

float readTemperatureC() {
#if USE_SIMULATED_SENSOR
  // Simulated temperature for dashboard-only tests.
  float seconds = millis() / 1000.0;
  return 22.0 + 2.0 * sin(seconds / 30.0);
#else
  sensors.requestTemperatures();
  return sensors.getTempCByIndex(0);
#endif
}

bool validTemperature(float t) {
  if (isnan(t)) return false;
  if (t == -127.0) return false;
  if (t < -50.0 || t > 125.0) return false;
  return true;
}
