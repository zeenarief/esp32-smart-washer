#include "NetworkManager.h"
#include "Config.h"
#include <WiFiManager.h>

void NetworkManager::init() {
    Serial.println("Memulai WiFi Manager...");

    // Inisiasi objek WiFiManager (hanya berjalan secara lokal di scope ini)
    WiFiManager wifiManager;

    // Opsional: Matikan debug output dari WiFiManager jika terminal terlalu penuh
    // wifiManager.setDebugOutput(false);

    Serial.print("Mencoba koneksi. Jika gagal, hubungkan ke WiFi: ");
    Serial.println(AP_NAME);

    // autoConnect() akan memblokir (non-return) sampai alat berhasil connect ke WiFi.
    // Jika tidak ada WiFi tersimpan, ia akan memancarkan SSID (AP_NAME).
    // User harus connect HP ke SSID itu, dan browser akan otomatis terbuka (Captive Portal).
    if (!wifiManager.autoConnect(AP_NAME)) {
        Serial.println("Gagal terhubung dan timeout hit. Mereset ESP32...");
        delay(3000);
        ESP.restart(); // Jika mentok, reset perangkat dan coba lagi
    }

    // Jika kode sampai di baris ini, artinya ESP32 sudah sukses terkoneksi ke WiFi router!
    Serial.println("\nWiFi Terhubung ke Router!");
    Serial.print("IP Address: ");
    Serial.println(WiFi.localIP());
}

bool NetworkManager::isConnected() {
    return WiFi.status() == WL_CONNECTED;
}

String NetworkManager::getMacAddress() {
    return WiFi.macAddress();
}

void NetworkManager::resetSettings() {
    WiFiManager wifiManager;
    wifiManager.resetSettings();
    Serial.println("Kredensial WiFi telah dihapus!");
}