#pragma once

#include <Arduino.h>

String modeToString();
bool isNightPeriod();
float activeTargetC();
void writeActuatorPin(bool on);
void setActuator(bool on);
void updateControl();
void printStatusLine();
