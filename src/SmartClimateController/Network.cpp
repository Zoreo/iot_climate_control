#include "Network.h"

#include <Arduino.h>
#include <WiFi.h>
#include <string.h>

#include "Config.h"

namespace {
void startAccessPoint() {
  WiFi.mode(WIFI_AP);
  WiFi.softAP(AP_SSID, AP_PASSWORD);
  Serial.println("Wi-Fi AP mode started.");
  Serial.print("SSID: ");
  Serial.println(AP_SSID);
  Serial.print("Password: ");
  Serial.println(AP_PASSWORD);
  Serial.print("Open dashboard: http://");
  Serial.println(WiFi.softAPIP());
}
}  // namespace

void connectWiFi() {
  if (String(WIFI_SSID) == "YOUR_WIFI_NAME" || strlen(WIFI_SSID) == 0) {
    startAccessPoint();
    return;
  }

  WiFi.mode(WIFI_STA);
  WiFi.begin(WIFI_SSID, WIFI_PASSWORD);
  Serial.print("Connecting to Wi-Fi");

  unsigned long started = millis();
  while (WiFi.status() != WL_CONNECTED && millis() - started < 10000UL) {
    delay(500);
    Serial.print(".");
  }
  Serial.println();

  if (WiFi.status() == WL_CONNECTED) {
    Serial.println("Connected to Wi-Fi.");
    Serial.print("Open dashboard: http://");
    Serial.println(WiFi.localIP());
  } else {
    Serial.println("Wi-Fi connection failed. Starting fallback AP.");
    startAccessPoint();
  }
}
