#include "config.h"
#include <BlynkSimpleEsp32.h>

bool manualMode = false;
bool manualPump = false;
bool manualBackup = false;

BLYNK_WRITE(V4) { manualPump = param.asInt(); }
BLYNK_WRITE(V5) { manualBackup = param.asInt(); }
BLYNK_WRITE(V6) { manualMode = param.asInt(); }

void blynkTask(void *pvParameters) {

    while (!iswifiConnected) {
        vTaskDelay(1000 / portTICK_PERIOD_MS);
    }

    Blynk.config(BLYNK_AUTH_TOKEN);

    while (!Blynk.connected()) {
        Blynk.connect();
        vTaskDelay(1000 / portTICK_PERIOD_MS);
    }

    for (;;) {
        Blynk.run();
        vTaskDelay(10 / portTICK_PERIOD_MS);
    }
}