#include <Arduino.h>
#include <WiFi.h>

// --- KONFIGURASI WIFI ---
const char* ssid     = "Kost GF";     // Ganti dengan SSID Wi-Fi
const char* password = "5Dnyaman"; // Ganti dengan Password Wi-Fi

#define LED_PIN 2 // LED bawaan ESP32

void setup() {
  Serial.begin(115200);
  pinMode(LED_PIN, OUTPUT);

  Serial.println("");
  Serial.print("Menghubungkan ke ");
  Serial.println(ssid);

  WiFi.begin(ssid, password);

  // Selama belum konek, LED akan berkedip cepat
  while (WiFi.status() != WL_CONNECTED) {
    digitalWrite(LED_PIN, HIGH);
    delay(100);
    digitalWrite(LED_PIN, LOW);
    delay(100);
    Serial.print(".");
  }

  // Jika sudah konek, LED akan menyala terus
  digitalWrite(LED_PIN, HIGH); 
  
  Serial.println("");
  Serial.println("WiFi Terhubung!");
  Serial.print("IP Address: ");
  Serial.println(WiFi.localIP()); // Ini alamat ESP32 kamu di jaringan
}

void loop() {
  // Biarkan LED menyala sebagai tanda koneksi aktif
  if (WiFi.status() == WL_CONNECTED) {
    digitalWrite(LED_PIN, HIGH);
  } else {
    // Jika koneksi putus, LED mati
    digitalWrite(LED_PIN, LOW);
  }
}