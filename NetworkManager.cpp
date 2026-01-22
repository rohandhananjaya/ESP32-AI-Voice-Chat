#include "NetworkManager.h"
#include <Arduino.h>

void CustomNetworkManager::connect(const char* ssid, const char* password) {
    WiFi.mode(WIFI_STA);
    WiFi.begin(ssid, password);
    
    Serial.print("[Network] Connecting to WiFi");
    while (WiFi.status() != WL_CONNECTED) {
        Serial.print(".");
        delay(500);
    }
    Serial.println("\n[Network] WiFi Connected: " + WiFi.localIP().toString());
}

bool CustomNetworkManager::isConnected() {
    return WiFi.status() == WL_CONNECTED;
}
