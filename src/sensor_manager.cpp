#include "config.h"
#include <DHT.h>

DHT dht(DHTPIN, DHTTYPE);

float t = 0, h = 0, soil = 0, water = 0;

#define TANK_HEIGHT 10.0
#define FULL_OFFSET 1.5

float readWaterLevel() {
    long duration;
    digitalWrite(TRIG_PIN, LOW);
    delayMicroseconds(2);
    digitalWrite(TRIG_PIN, HIGH);
    delayMicroseconds(10);
    digitalWrite(TRIG_PIN, LOW);

    duration = pulseIn(ECHO_PIN, HIGH, 20000);
    float distance = duration * 0.0343 / 2;

    float waterHeight = TANK_HEIGHT - (distance - FULL_OFFSET);
    waterHeight = constrain(waterHeight, 0, TANK_HEIGHT);

    return (waterHeight / TANK_HEIGHT) * 100.0;
}

void sensorTask(void *pvParameters) {
    dht.begin();

    for (;;) {
        h = dht.readHumidity();
        t = dht.readTemperature();

        soil = map(analogRead(SOIL_PIN), 4000, 1000, 0, 100);
        soil = constrain(soil, 0, 100);

        water = readWaterLevel();

        vTaskDelay(1000 / portTICK_PERIOD_MS);
    }
}