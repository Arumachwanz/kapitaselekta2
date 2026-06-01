#include <SPI.h>
#include <LoRa.h>

// Ubah ke 1 untuk transmitter, 0 untuk receiver.
#define ROLE_TRANSMITTER 1

// Pin SPI ESP32-S3
#define LORA_SCK   12
#define LORA_MISO  13
#define LORA_MOSI  11
#define LORA_SS    10

// Pin kontrol LoRa
#define LORA_RST   5
#define LORA_DIO0  4

// Sesuaikan dengan frekuensi modul LoRa yang dipakai.
// 433E6, 868E6, atau 915E6.
#define LORA_BAND  433E6

void setup() {
  Serial.begin(115200);
  while (!Serial) {
    delay(10);
  }

  SPI.begin(LORA_SCK, LORA_MISO, LORA_MOSI, LORA_SS);
  LoRa.setPins(LORA_SS, LORA_RST, LORA_DIO0);

  if (!LoRa.begin(LORA_BAND)) {
    Serial.println("Gagal inisialisasi LoRa. Cek wiring, frekuensi, dan pin board.");
    while (true) {
      delay(1000);
    }
  }

#if ROLE_TRANSMITTER
  Serial.println("Mode: TRANSMITTER");
  Serial.println("Ketik pesan di Serial Monitor lalu kirim.");
#else
  Serial.println("Mode: RECEIVER");
  Serial.println("Menunggu pesan masuk...");
#endif
}

void loop() {
#if ROLE_TRANSMITTER
  if (Serial.available()) {
    String message = Serial.readStringUntil('\n');
    message.trim();

    if (message.length() > 0) {
      LoRa.beginPacket();
      LoRa.print(message);
      LoRa.endPacket();

      Serial.print("Terkirim: ");
      Serial.println(message);
    }
  }
#else
  int packetSize = LoRa.parsePacket();
  if (packetSize) {
    String receivedMessage;

    while (LoRa.available()) {
      receivedMessage += (char)LoRa.read();
    }

    Serial.print("Diterima: ");
    Serial.println(receivedMessage);
  }
#endif
}