#include "config.h"
#include <WiFiManager.h>

bool iswifiConnected = false;

void WiFiconfigtask(void *pvParameters) {
    WiFiManager wifiManager;

    if (!wifiManager.autoConnect("GreenHouseAP", "123456789")) {
        ESP.restart();
    }

    iswifiConnected = true;
    vTaskDelete(NULL);
}