#ifndef BUZZER_H
#include <Arduino.h>

#define BUZZER_H
#define BUZZER_PIN   26
#define BUTTON_PIN   25

void setupDoorBell();

bool ringDoorBell();

#endif

