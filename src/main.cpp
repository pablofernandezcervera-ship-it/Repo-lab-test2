#include <Arduino.h>
#include <DHT.h>

const uint8_t PIN_SENSOR = 4;          // DATA del DHT22
const uint8_t PIN_LED = 26;            // LED con resistencia de 220 ohm
const float UMBRAL_C = 28.0;           // Umbral de alarma en grados C
const unsigned long PERIODO_MS = 1000; // Una lectura por segundo

DHT dht(PIN_SENSOR, DHT22);
unsigned long tAnterior = 0;

void setup() {
  Serial.begin(115200);
  pinMode(PIN_LED, OUTPUT);
  digitalWrite(PIN_LED, LOW); // Inicia con el LED apagado
  dht.begin();
  Serial.println("DHT22 listo");
}

void loop() {
  if (millis() - tAnterior >= PERIODO_MS) {
    tAnterior = millis();
    float temperatura = dht.readTemperature(); // En grados Celsius

    if (isnan(temperatura)) {
      // Si falla la lectura del sensor, apagamos el LED por seguridad para no dar una falsa alarma
      digitalWrite(PIN_LED, LOW);
      Serial.println("Error: no se pudo leer el DHT22. LED: APAGADO");
    } else {
      Serial.print("Temperatura: ");
      Serial.print(temperatura, 1);
      Serial.print(" C | ");

      if (temperatura >= UMBRAL_C) {
        digitalWrite(PIN_LED, HIGH);
        Serial.println("LED: ENCENDIDO (Umbral alcanzado)");
      } else {
        digitalWrite(PIN_LED, LOW);
        Serial.println("LED: APAGADO");
      }
    }
  }
}