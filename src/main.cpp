#include "config.h"
#include "wifi_manager.h"
#include "blynk_manager.h"
#include "sensor_manager.h"
#include "control_manager.h"

void setup() {
    Serial.begin(115200);

    pinMode(TRIG_PIN, OUTPUT);
    pinMode(ECHO_PIN, INPUT);

    xTaskCreatePinnedToCore(WiFiconfigtask, "WiFi", 4096, NULL, 3, NULL, 1);
    xTaskCreatePinnedToCore(blynkTask, "Blynk", 8192, NULL, 1, NULL, 1);
    xTaskCreatePinnedToCore(sensorTask, "Sensor", 4096, NULL, 1, NULL, 1);

    xTaskCreatePinnedToCore(manualTask, "Manual", 4096, NULL, 2, NULL, 1);
    xTaskCreatePinnedToCore(controlTask, "Control", 2048, NULL, 2, NULL, 1);
    xTaskCreatePinnedToCore(backupTask, "Backup", 2048, NULL, 2, NULL, 1);
}

void loop() {}