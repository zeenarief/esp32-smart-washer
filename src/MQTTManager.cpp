#include "MQTTManager.h"
#include "Config.h"
#include <ArduinoJson.h>

// Pointer global agar fungsi statis callbackWrapper bisa mengakses instance class ini
MQTTManager* mqttInstance = nullptr;

MQTTManager::MQTTManager() : client(espClient) {
    mqttInstance = this;
}

void MQTTManager::init(String mac, CommandCallback callback) {
    macAddress = mac;
    commandTopic = "mesincuci/" + macAddress + "/command";
    statusTopic = "mesincuci/" + macAddress + "/status";
    onCommandReceived = callback;

    client.setServer(MQTT_BROKER, MQTT_PORT);
    client.setCallback(MQTTManager::callbackWrapper);
}

void MQTTManager::reconnect() {
    // Loop hingga terkoneksi kembali
    while (!client.connected()) {
        Serial.print("Menghubungkan ke MQTT Broker... ");

        // Gunakan MAC Address sebagai Client ID agar unik
        if (client.connect(macAddress.c_str(), MQTT_USER, MQTT_PASS)) {
            Serial.println("Terhubung!");
            client.subscribe(commandTopic.c_str());
            Serial.println("Subscribed ke topik: " + commandTopic);
        } else {
            Serial.print("Gagal, rc=");
            Serial.print(client.state());
            Serial.println(" Coba lagi dalam 5 detik...");
            delay(5000);
        }
    }
}

void MQTTManager::loop() {
    if (!client.connected()) {
        reconnect();
    }
    client.loop();
}

void MQTTManager::callbackWrapper(char* topic, byte* payload, unsigned int length) {
    if (mqttInstance) {
        mqttInstance->handleCallback(topic, payload, length);
    }
}

void MQTTManager::handleCallback(char* topic, byte* payload, unsigned int length) {
    StaticJsonDocument<256> doc;
    DeserializationError error = deserializeJson(doc, payload, length);

    if (error) {
        Serial.println("Gagal mem-parsing JSON MQTT");
        return;
    }

    const char* cmd = doc["cmd"];
    int duration = doc["dur"] | 0;

    // Teruskan data ke main.cpp melalui callback
    if (onCommandReceived) {
        onCommandReceived(cmd, duration);
    }
}

void MQTTManager::publishStatus(String state, int remainingTime) {
    if (!client.connected()) return;

    StaticJsonDocument<200> doc;
    doc["state"] = state;
    doc["rem_time"] = remainingTime;

    char jsonBuffer[256];
    serializeJson(doc, jsonBuffer);

    client.publish(statusTopic.c_str(), jsonBuffer);
}