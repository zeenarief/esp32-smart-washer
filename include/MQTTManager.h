#ifndef MQTT_MANAGER_H
#define MQTT_MANAGER_H

#include <Arduino.h>
#include <PubSubClient.h>
#include <WiFiClient.h>
#include <functional>

// Tipe data untuk callback ketika ada pesan masuk
typedef std::function<void(const char* cmd, int duration)> CommandCallback;

class MQTTManager {
private:
    WiFiClient espClient;
    PubSubClient client;

    String macAddress;
    String commandTopic;
    String statusTopic;

    CommandCallback onCommandReceived;

    void reconnect();

    // Fungsi statis yang dibutuhkan oleh library PubSubClient
    static void callbackWrapper(char* topic, byte* payload, unsigned int length);
    void handleCallback(char* topic, byte* payload, unsigned int length);

public:
    MQTTManager();
    void init(String mac, CommandCallback callback);
    void loop();
    void publishStatus(String state, int remainingTime);
};

#endif