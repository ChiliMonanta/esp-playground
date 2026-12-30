#include <Arduino.h>

// Blue LED on the ESP-01S. It is active low: LOW = on.
constexpr uint8_t LED_PIN = 2;

void setup() {
  Serial.begin(115200);
  pinMode(LED_PIN, OUTPUT);
  Serial.println();
  Serial.println("ESP-01S started");
}

void loop() {
  digitalWrite(LED_PIN, LOW);
  Serial.println("LED on");
  delay(500);

  digitalWrite(LED_PIN, HIGH);
  Serial.println("LED off");
  delay(500);
}
