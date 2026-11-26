#include <Arduino.h>

void setup() {
  Serial.begin(115200);
  delay(1000);
  Serial.println("Arranque correcto");
}

void loop() {
  Serial.println("Hola Mundo");
  delay(1000);
}