#include <ESP8266WiFi.h>
#include "DHT.h"

// ===== KONFIGURASI WIFI =====
const char* ssid = "realme8";
const char* password = "12345678";

// ===== KONFIGURASI DHT22 =====
#define DHTPIN 12       // pin data DHT22 (D6 pada Wemos)
#define DHTTYPE DHT22
DHT dht(DHTPIN, DHTTYPE);

// ===== KONFIGURASI SENSOR HUJAN =====
#define RAIN_DO 14      // pin DO sensor hujan (D5 pada Wemos)

// Interval delay
unsigned long lastMillis = 0;
unsigned long interval = 15000; // 15 detik

void connectWiFi() {
  if (WiFi.status() == WL_CONNECTED) return;

  Serial.println("\n[WiFi] Menghubungkan...");
  WiFi.begin(ssid, password);

  int retry = 0;
  while (WiFi.status() != WL_CONNECTED && retry < 20) {
    delay(500);
    Serial.print(".");
    retry++;
  }

  if (WiFi.status() == WL_CONNECTED) {
    Serial.println("\n[WiFi] Terhubung!");
    Serial.print("IP Address: ");
    Serial.println(WiFi.localIP());
  } else {
    Serial.println("\n[WiFi] Gagal terhubung!");
  }
}

void setup() {
  Serial.begin(9600);
  delay(1000);

  Serial.println("=======================================");
  Serial.println("   MONITORING DHT22 & SENSOR HUJAN");
  Serial.println("      Board : WeMos / ESP8266");
  Serial.println("=======================================");

  dht.begin();
  pinMode(RAIN_DO, INPUT);  // Input digital sensor hujan
  connectWiFi();
}

void loop() {
  connectWiFi();

  if (millis() - lastMillis >= interval) {
    lastMillis = millis();

    // ===== BACA DHT22 =====
    float humidity = dht.readHumidity();
    float temperature = dht.readTemperature();

    if (isnan(humidity) || isnan(temperature)) {
      Serial.println("[ERROR] Gagal membaca DHT22!");
      return;
    }

    // ===== BACA SENSOR HUJAN DO =====
    int rainDigital = digitalRead(RAIN_DO);
    String rainStatus = (rainDigital == LOW) ? "🌧 HUJAN TERDETEKSI" : "☀ CUACA KERING";

    // ===== TAMPIL SERIAL =====
    Serial.println("=======================================");
    Serial.print("Suhu           : ");
    Serial.print(temperature, 1);
    Serial.println(" °C");

    Serial.print("Kelembapan     : ");
    Serial.print(humidity, 1);
    Serial.println(" %");

    Serial.print("Rain Sensor DO : ");
    Serial.print(rainDigital);
    Serial.print(" -> ");
    Serial.println(rainStatus);

    Serial.print("WiFi           : ");
    Serial.println(WiFi.status() == WL_CONNECTED ? "Terhubung" : "Tidak");

    Serial.print("RINGKASAN      : T=");
    Serial.print(temperature, 1);
    Serial.print("C, H=");
    Serial.print(humidity, 1);
    Serial.print("%, Status=");
    Serial.println(rainStatus);
    Serial.println("=======================================\n");
  }
}