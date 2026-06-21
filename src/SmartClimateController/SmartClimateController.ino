#include <Arduino.h>

#include "AppState.h"
#include "ClimateLogic.h"
#include "Config.h"
#include "Network.h"
#include "Sensor.h"
#include "WebDashboard.h"

void setup() {
  pinMode(PIN_ACTUATOR, OUTPUT);
  pinMode(PIN_STATUS_LED, OUTPUT);
  writeActuatorPin(false);

  Serial.begin(115200);
  delay(500);
  Serial.println();
  Serial.println("IoT Smart Climate Controller starting...");

  setupSensor();

  startMs = millis();
  lastSwitchMs = 0;

  connectWiFi();
  setupWebServer();
}

void loop() {
  handleWebClient();

  unsigned long now = millis();
  if (now - lastReadMs >= READ_EVERY_MS) {
    lastReadMs = now;

    currentTempC = readTemperatureC();
    sensorOk = validTemperature(currentTempC);

    updateControl();
    printStatusLine();
  }
}
