#ifndef NETWORK_MANAGER_H
#define NETWORK_MANAGER_H

#include <WiFi.h>

class CustomNetworkManager {
public:
    static void connect(const char* ssid, const char* password);
    static bool isConnected();
};

#endif // NETWORK_MANAGER_H
