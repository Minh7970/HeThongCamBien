#include "config.h"

bool backupRunning = false;

void manualTask(void *pvParameters) {
    pinMode(RELAY_PIN, OUTPUT);
    pinMode(RELAY_BACKUP_PIN, OUTPUT);

    for (;;) {
        if (manualMode) {
            digitalWrite(RELAY_PIN, manualPump);
            digitalWrite(RELAY_BACKUP_PIN, manualBackup);
        }
        vTaskDelay(500 / portTICK_PERIOD_MS);
    }
}

void backupTask(void *pvParameters) {
    pinMode(RELAY_BACKUP_PIN, OUTPUT);

    for (;;) {
        if (!manualMode) {
            if (water < 30) {
                digitalWrite(RELAY_BACKUP_PIN, HIGH);
                backupRunning = true;
            } else if (water >= 80) {
                digitalWrite(RELAY_BACKUP_PIN, LOW);
                backupRunning = false;
            }
        }
        vTaskDelay(1000 / portTICK_PERIOD_MS);
    }
}

void controlTask(void *pvParameters) {
    pinMode(RELAY_PIN, OUTPUT);

    for (;;) {
        if (!manualMode) {
            if (backupRunning) {
                digitalWrite(RELAY_PIN, soil < 30);
            } else {
                if (water < 30) digitalWrite(RELAY_PIN, LOW);
                else digitalWrite(RELAY_PIN, soil < 30);
            }
        }
        vTaskDelay(1000 / portTICK_PERIOD_MS);
    }
}