#pragma once

#include <Arduino.h>

enum ControlMode {
  MODE_AUTO,
  MODE_MANUAL_ON,
  MODE_MANUAL_OFF
};

extern ControlMode controlMode;
extern bool actuatorOn;
extern bool sensorOk;
extern float currentTempC;
extern float targetDayC;
extern float targetNightC;
extern String systemStatus;

extern unsigned long startMs;
extern unsigned long lastReadMs;
extern unsigned long lastSwitchMs;
