#include <Arduino.h>
#include "NetworkManager.h"
#include "MQTTManager.h"
#include "HardwareController.h"

NetworkManager network;
MQTTManager mqtt;
HardwareController washer;

unsigned long lastStatusUpdate = 0;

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

    // Publish status ke server Golang setiap 5 detik
    if (millis() - lastStatusUpdate >= 5000) {
        String stateStr = "IDLE";
        if (washer.getState() == WASHING) stateStr = "WASHING";
        if (washer.getState() == SPINNING) stateStr = "SPINNING";

        mqtt.publishStatus(stateStr, washer.getRemainingTimeMinutes());
        lastStatusUpdate = millis();
    }
}