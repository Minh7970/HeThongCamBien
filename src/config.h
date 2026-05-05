#ifndef CONFIG_H
#define CONFIG_H

#include <Arduino.h>

// ===== PIN =====
#define DHTPIN 4
#define RELAY_PIN 26
#define RELAY_BACKUP_PIN 25
#define SOIL_PIN 35
#define TRIG_PIN 5
#define ECHO_PIN 19

#define DHTTYPE DHT11

// ===== WIFI + BLYNK =====
#define BLYNK_TEMPLATE_ID "TMPL6QJI-dsUJ"
#define BLYNK_TEMPLATE_NAME "GreenHouse"
#define BLYNK_AUTH_TOKEN "CEygRiYhx5WH-Pg3k7d_zuzBSD4F74HC"

// ===== BIẾN CHIA SẺ =====
extern float t, h, soil, water;
extern bool manualMode, manualPump, manualBackup;
extern bool backupRunning;
extern bool iswifiConnected;

#endif