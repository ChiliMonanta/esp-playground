#include <Arduino.h>
#include <ArduinoOTA.h>
#include <ESP8266WiFi.h>

#if !__has_include("secrets.h")
#error "Copy include/secrets.example.h to include/secrets.h and fill it in"
#endif
#include "secrets.h"

// Blue LED on the ESP-01S. It is active low: LOW = on.
constexpr uint8_t LED_PIN = 2;
constexpr uint32_t BLINK_MS = 500;

bool otaStarted = false;
uint32_t lastBlink = 0;

void startOta() {
  ArduinoOTA.setPassword(OTA_PASSWORD);
  ArduinoOTA.onStart([]() { Serial.println("OTA starting"); });
  ArduinoOTA.onEnd([]() { Serial.println("OTA done, restarting"); });
  ArduinoOTA.onError([](ota_error_t error) { Serial.printf("OTA error: %u\n", error); });
  ArduinoOTA.begin();
  otaStarted = true;

  Serial.print("Ready for OTA at ");
  Serial.println(WiFi.localIP());
}

void setup() {
  Serial.begin(115200);
  Serial.println();
  pinMode(LED_PIN, OUTPUT);

  WiFi.mode(WIFI_STA);
  WiFi.begin(WIFI_SSID, WIFI_PASSWORD);
  Serial.println("Connecting to wifi");
}

void loop() {
  if (!otaStarted && WiFi.status() == WL_CONNECTED) {
    startOta();
  }
  if (otaStarted) {
    // Must be called often. Avoid long delay() calls in loop().
    ArduinoOTA.handle();
  }

  if (millis() - lastBlink >= BLINK_MS) {
    lastBlink = millis();
    digitalWrite(LED_PIN, !digitalRead(LED_PIN));
  }
}
