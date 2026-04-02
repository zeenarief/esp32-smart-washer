#include <Arduino.h>
#include "NetworkManager.h"
#include "MQTTManager.h"
#include "HardwareController.h"

NetworkManager network;
MQTTManager mqtt;
HardwareController washer;

unsigned long lastStatusUpdate = 0;
int lastState = -1;

// Fungsi ini akan dipanggil oleh MQTTManager saat ada pesan JSON masuk
void onRemoteCommand(const char* cmd, int duration) {
    if (strcmp(cmd, "wash") == 0) {
        washer.startWash(duration);
    } else if (strcmp(cmd, "spin") == 0) {
        washer.startSpin(duration);
    } else if (strcmp(cmd, "stop") == 0) {
        washer.stop();
    }
}

void setup() {
    Serial.begin(115200);
    Serial.println("Memulai Sistem Smart Washer...");

    // 1. Inisialisasi Hardware (Relay)
    washer.init();

    // 2. Inisialisasi WiFi
    network.init();

    // 3. Inisialisasi MQTT dengan memberikan MAC Address dan fungsi callback
    String mac = network.getMacAddress();
    Serial.println("MAC Address Perangkat: " + mac);
    mqtt.init(mac, onRemoteCommand);
}

void loop() {
    // Jalankan service MQTT secara background
    mqtt.loop();

    // Update state machine mesin cuci (non-blocking)
    washer.update();

    // Ambil status saat ini
    int currentState = washer.getState();

    // Deteksi jika terjadi pergantian status seketika itu juga (misal dari IDLE ke WASHING)
    bool stateChanged = (currentState != lastState);

    // Tentukan interval dinamis berdasarkan status
    unsigned long publishInterval = 5000; // Default 5 detik untuk IDLE
    if (currentState == WASHING || currentState == SPINNING) {
        publishInterval = 1000; // 1 detik saat sedang bekerja (agar timer real-time)
    }

    // PUBLISH JIKA: Ada perubahan status (Event-Driven) ATAU Waktu interval telah habis (Polling)
    if (stateChanged || (millis() - lastStatusUpdate >= publishInterval)) {

        String stateStr = "IDLE";
        if (currentState == WASHING) stateStr = "WASHING";
        if (currentState == SPINNING) stateStr = "SPINNING";

        // Konversi sisa waktu ke detik (jika fungsi getRemainingTimeSeconds() mengembalikan detik, langsung gunakan)
        int remainingTime = washer.getRemainingTimeSeconds();

        mqtt.publishStatus(stateStr, remainingTime);

        // Reset timer dan update status terakhir
        lastStatusUpdate = millis();
        lastState = currentState;
    }
}