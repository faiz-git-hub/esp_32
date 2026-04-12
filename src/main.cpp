#include <Arduino.h>
#include <DHT.h>

// --- KONFIGURASI PIN ---
#define DHTPIN 5       // Pin data DHT11 di GPIO 5 
#define DHTTYPE DHT11
#define LED_BUILTIN 2  // LED biru bawaan ESP32 di GPIO 2

DHT dht(DHTPIN, DHTTYPE);

void setup() {
  Serial.begin(115200);
  pinMode(LED_BUILTIN, OUTPUT);
  
  Serial.println(F("--- Monitoring Suhu (Fahrenheit) Dimulai ---"));
  dht.begin();
}

void loop() {
  // Nyalakan LED saat mulai membaca (indikator "sedang bekerja")
  digitalWrite(LED_BUILTIN, HIGH); 

  // Membaca suhu dalam Fahrenheit (isFahrenheit = true)
  float f = dht.readTemperature(true);
  float h = dht.readHumidity();

  // Matikan LED setelah selesai membaca
  digitalWrite(LED_BUILTIN, LOW);

  // Cek jika sensor gagal terbaca
  if (isnan(f) || isnan(h)) {
    Serial.println(F("Gagal membaca sensor! Periksa kabel DHT11 kamu."));
  } else {
    Serial.print(F("Kelembapan: "));
    Serial.print(h);
    Serial.print(F("%  |  Suhu: "));
    Serial.print(f);
    Serial.println(F("°F"));
  }

  // Jeda 2 detik agar pembacaan stabil
  delay(2000);
}