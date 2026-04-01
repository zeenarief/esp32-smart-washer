#ifndef NETWORK_MANAGER_H
#define NETWORK_MANAGER_H

#include <Arduino.h>

class NetworkManager {
public:
    void init();
    bool isConnected();
    String getMacAddress();
    void resetSettings();
};

#endif