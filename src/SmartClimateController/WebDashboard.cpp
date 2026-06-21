#include "WebDashboard.h"

#include <WebServer.h>

#include "AppState.h"
#include "ClimateLogic.h"
#include "Config.h"
#include "DashboardHtml.h"

namespace {
WebServer server(80);

String statusJson() {
  String json = "{";
  json += "\"temperatureC\":";
  if (sensorOk) {
    json += String(currentTempC, 2);
  } else {
    json += "null";
  }
  json += ",\"sensorOk\":" + String(sensorOk ? "true" : "false");
  json += ",\"period\":\"" + String(isNightPeriod() ? "NIGHT" : "DAY") + "\"";
  json += ",\"mode\":\"" + modeToString() + "\"";
  json += ",\"targetDayC\":" + String(targetDayC, 1);
  json += ",\"targetNightC\":" + String(targetNightC, 1);
  json += ",\"activeTargetC\":" + String(activeTargetC(), 1);
  json += ",\"hysteresisC\":" + String(HYST_C, 1);
  json += ",\"overheatC\":" + String(OVERHEAT_C, 1);
  json += ",\"actuatorOn\":" + String(actuatorOn ? "true" : "false");
  json += ",\"systemStatus\":\"" + systemStatus + "\"";
  json += ",\"uptimeSeconds\":" + String(millis() / 1000UL);
  json += "}";
  return json;
}

void handleRoot() {
  server.send_P(200, "text/html", INDEX_HTML);
}

void handleStatus() {
  server.send(200, "application/json", statusJson());
}

void handleMode() {
  String value = server.arg("value");
  value.toLowerCase();

  if (value == "auto") {
    controlMode = MODE_AUTO;
  } else if (value == "on") {
    controlMode = MODE_MANUAL_ON;
  } else if (value == "off") {
    controlMode = MODE_MANUAL_OFF;
  } else {
    server.send(400, "application/json", "{\"ok\":false,\"error\":\"invalid mode\"}");
    return;
  }

  updateControl();
  server.send(200, "application/json", "{\"ok\":true}");
}

void handleSet() {
  bool changed = false;

  if (server.hasArg("day")) {
    float value = server.arg("day").toFloat();
    if (value >= 10.0 && value <= 35.0) {
      targetDayC = value;
      changed = true;
    }
  }

  if (server.hasArg("night")) {
    float value = server.arg("night").toFloat();
    if (value >= 10.0 && value <= 35.0) {
      targetNightC = value;
      changed = true;
    }
  }

  if (!changed) {
    server.send(400, "application/json", "{\"ok\":false,\"error\":\"no valid target supplied\"}");
    return;
  }

  updateControl();
  server.send(200, "application/json", "{\"ok\":true}");
}
}  // namespace

void setupWebServer() {
  server.on("/", handleRoot);
  server.on("/api/status", handleStatus);
  server.on("/api/mode", handleMode);
  server.on("/api/set", handleSet);
  server.begin();
  Serial.println("HTTP server started.");
}

void handleWebClient() {
  server.handleClient();
}
