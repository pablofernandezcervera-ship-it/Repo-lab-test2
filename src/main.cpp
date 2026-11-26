#include <Arduino.h>
#include <WiFi.h>
#include <HTTPClient.h>
#include <DHT.h>

// 1. Configuración Wi-Fi y ThingsBoard (SOLO RELLENA TU WIFI)
const char* WIFI_SSID = "Galaxy A129532";
const char* WIFI_PASS = "kudw5791";
const char* TB_SERVER = "http://eu.thingsboard.cloud";
const char* TB_TOKEN  = "F5vhbx29fxzS9ZG5mSyR";

// 2. Pines y configuración del termómetro
const uint8_t PIN_SENSOR = 4;          // DATA del DHT22
const uint8_t PIN_LED = 26;            // LED con resistencia de 220 ohm
const float UMBRAL_C = 28.0;           // Umbral de alarma en grados C
const unsigned long PERIODO_MS = 1000; // Lectura y envío cada segundo

DHT dht(PIN_SENSOR, DHT22);
unsigned long tAnterior = 0;

void setup() {
  Serial.begin(115200);
  pinMode(PIN_LED, OUTPUT);
  digitalWrite(PIN_LED, LOW);
  dht.begin();

  WiFi.begin(WIFI_SSID, WIFI_PASS);
  Serial.print("Conectando a Wi-Fi");
  while (WiFi.status() != WL_CONNECTED) {
    delay(500);
    Serial.print(".");
  }
  Serial.println("\nWi-Fi conectado correctamente");
}

void loop() {
  if (millis() - tAnterior >= PERIODO_MS) {
    tAnterior = millis();
    float temperatura = dht.readTemperature();

    if (isnan(temperatura)) {
      digitalWrite(PIN_LED, LOW);
      Serial.println("Error: no se pudo leer el DHT22. LED: APAGADO");
      return;
    }

    int estadoLed = (temperatura >= UMBRAL_C) ? 1 : 0;
    digitalWrite(PIN_LED, estadoLed ? HIGH : LOW);

    Serial.print("Temperatura: ");
    Serial.print(temperatura, 1);
    Serial.print(" C | LED: ");
    Serial.print(estadoLed ? "ENCENDIDO" : "APAGADO");

    // Envío de telemetría a ThingsBoard (temperatura y estado del LED)
    if (WiFi.status() == WL_CONNECTED) {
      HTTPClient http;
      String url = String(TB_SERVER) + "/api/v1/" + TB_TOKEN + "/telemetry";
      http.begin(url);
      http.addHeader("Content-Type", "application/json");

      String payload = "{\"temperatura\":" + String(temperatura, 1) + ",\"led\":" + String(estadoLed) + "}";
      int httpCode = http.POST(payload);

      Serial.print(" | HTTP: ");
      Serial.println(httpCode); // 200 indica que ThingsBoard lo ha recibido bien
      http.end();
    } else {
      Serial.println(" | Wi-Fi desconectado");
    }
  }
}