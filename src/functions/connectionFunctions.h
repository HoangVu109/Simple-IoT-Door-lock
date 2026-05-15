#ifndef WIFIMANAGER_H
#define WIFIMANAGER_H


#include <WiFiManager.h>
#include "../modules/servo.h"
#include "../modules/screen.h"
#include "../modules/buzzer.h"

#define WIFI_PIN   13
#define BLYNK_PIN 12

void wifiInfoConfig();

void setupWifi();

void setupBlynk();

// void setupLed();

void setupConnection();

void setLed(int8_t pin, bool b);

void runConnection();

void blynkOpenNoti(String msg);

void blynkBellNoti(String msg);

void checkConnection();

// void connectionSetup();

#endif

