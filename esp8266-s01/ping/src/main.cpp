#include <Arduino.h>
#include <ArduinoOTA.h>
#include <ESP8266HTTPClient.h>
#include <ESP8266WiFi.h>

#if !__has_include("secrets.h")
#error "Copy include/secrets.example.h to include/secrets.h and fill it in"
#endif
#include "secrets.h"

// Blue LED on the ESP-01S. It is active low: LOW = on.
constexpr uint8_t LED_PIN = 2;
constexpr uint32_t PING_MS = 10000;
constexpr uint16_t HTTP_TIMEOUT_MS = 2000;

bool otaStarted = false;
uint32_t lastPing = 0;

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

// Sends status to the server. Returns true if the server responded with 200.
bool sendPing() {
  char body[96];
  snprintf(body, sizeof(body), "{\"device\": \"esp01s\", \"uptime_s\": %lu, \"rssi\": %d}",
           static_cast<unsigned long>(millis() / 1000), static_cast<int>(WiFi.RSSI()));

  WiFiClient client;
  HTTPClient http;
  http.setTimeout(HTTP_TIMEOUT_MS);
  if (!http.begin(client, SERVER_URL)) {
    Serial.println("Invalid SERVER_URL");
    return false;
  }
  http.addHeader("Content-Type", "application/json");
  const int status = http.POST(body);
  http.end();

  if (status < 0) {
    Serial.printf("Ping failed: %s\n", HTTPClient::errorToString(status).c_str());
  } else {
    Serial.printf("Ping: server responded %d\n", status);
  }
  return status == HTTP_CODE_OK;
}

void setup() {
  Serial.begin(115200);
  Serial.println();
  pinMode(LED_PIN, OUTPUT);
  digitalWrite(LED_PIN, HIGH);

  WiFi.mode(WIFI_STA);
  WiFi.begin(WIFI_SSID, WIFI_PASSWORD);
  Serial.println("Connecting to wifi");
}

void loop() {
  const bool connected = WiFi.status() == WL_CONNECTED;

  if (!otaStarted && connected) {
    startOta();
    lastPing = millis() - PING_MS;  // Send the first ping right away.
  }
  if (otaStarted) {
    ArduinoOTA.handle();
  }

  if (connected && millis() - lastPing >= PING_MS) {
    lastPing = millis();
    // The LED is lit as long as the latest ping succeeded.
    digitalWrite(LED_PIN, sendPing() ? LOW : HIGH);
  }
}
