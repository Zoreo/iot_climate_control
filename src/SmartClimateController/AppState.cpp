#include "AppState.h"

#include <math.h>

#include "Config.h"

ControlMode controlMode = MODE_AUTO;
bool actuatorOn = false;
bool sensorOk = false;
float currentTempC = NAN;
float targetDayC = DEFAULT_TARGET_DAY_C;
float targetNightC = DEFAULT_TARGET_NIGHT_C;
String systemStatus = "BOOTING";

unsigned long startMs = 0;
unsigned long lastReadMs = 0;
unsigned long lastSwitchMs = 0;
