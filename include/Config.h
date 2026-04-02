#ifndef CONFIG_H
#define CONFIG_H

#include <Arduino.h>

// --- Konfigurasi WiFi Provisioning ---
const char* const AP_NAME = "SmartWasher_Setup";

// --- Konfigurasi MQTT (Sesuaikan IP Golang Anda) ---
const char* const MQTT_BROKER = "207.211.150.31";
const int MQTT_PORT = 1883;
const char* const MQTT_USER = "washer_device";
const char* const MQTT_PASS = "5ayangEla&Yusuf";

// --- Konfigurasi Pin Relay (Active LOW/HIGH tergantung modul relay Anda) ---
// Sesuaikan pin GPIO yang Anda gunakan di ESP32
const int PIN_RELAY_WASH_POWER = 25; // Relay 1: Mengalirkan arus utama pencuci
const int PIN_RELAY_WASH_DIR   = 26; // Relay 2: Arah putaran (NO = Kiri, NC = Kanan)
const int PIN_RELAY_SPIN_POWER = 27; // Relay 3: Mengalirkan arus pengering

#define RELAY_ON  LOW  // Ubah ke HIGH jika relay Anda Active High
#define RELAY_OFF HIGH // Ubah ke LOW jika relay Anda Active High

#endif