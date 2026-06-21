#include "ClimateLogic.h"

#include "AppState.h"
#include "Config.h"

String modeToString() {
  if (controlMode == MODE_AUTO) return "AUTO";
  if (controlMode == MODE_MANUAL_ON) return "MANUAL_ON";
  return "MANUAL_OFF";
}

bool isNightPeriod() {
  unsigned long elapsed = millis() - startMs;
  unsigned long cycle = DAY_LENGTH_MS + NIGHT_LENGTH_MS;
  unsigned long pos = elapsed % cycle;
  return pos >= DAY_LENGTH_MS;
}

float activeTargetC() {
  return isNightPeriod() ? targetNightC : targetDayC;
}

void writeActuatorPin(bool on) {
  if (RELAY_ACTIVE_LOW) {
    digitalWrite(PIN_ACTUATOR, on ? LOW : HIGH);
  } else {
    digitalWrite(PIN_ACTUATOR, on ? HIGH : LOW);
  }
  digitalWrite(PIN_STATUS_LED, on ? HIGH : LOW);
}

void setActuator(bool on) {
  if (actuatorOn == on) return;
  actuatorOn = on;
  writeActuatorPin(on);
  lastSwitchMs = millis();
}

void updateControl() {
  if (!sensorOk) {
    systemStatus = "SENSOR_FAIL_SAFE";
    setActuator(false);
    return;
  }

  if (currentTempC >= OVERHEAT_C) {
    systemStatus = "OVERHEAT_CUTOFF";
    setActuator(false);
    return;
  }

  systemStatus = "OK";

  if (controlMode == MODE_MANUAL_ON) {
    setActuator(true);
    return;
  }

  if (controlMode == MODE_MANUAL_OFF) {
    setActuator(false);
    return;
  }

  float target = activeTargetC();
  unsigned long minOff = isNightPeriod() ? MIN_OFF_NIGHT_MS : MIN_OFF_DAY_MS;
  unsigned long now = millis();
  bool minOffPassed = (lastSwitchMs == 0) || ((now - lastSwitchMs) >= minOff);

  if (actuatorOn) {
    if (currentTempC >= target + HYST_C) {
      setActuator(false);
    }
  } else {
    if (currentTempC <= target - HYST_C && minOffPassed) {
      setActuator(true);
    }
  }
}

void printStatusLine() {
  Serial.print("TempC=");
  if (sensorOk) {
    Serial.print(currentTempC, 2);
  } else {
    Serial.print("ERROR");
  }
  Serial.print(" | period=");
  Serial.print(isNightPeriod() ? "NIGHT" : "DAY");
  Serial.print(" | target=");
  Serial.print(activeTargetC(), 1);
  Serial.print(" | mode=");
  Serial.print(modeToString());
  Serial.print(" | actuator=");
  Serial.print(actuatorOn ? "ON" : "OFF");
  Serial.print(" | status=");
  Serial.println(systemStatus);
}
