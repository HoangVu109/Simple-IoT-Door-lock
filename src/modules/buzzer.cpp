#include "./buzzer.h"


unsigned long lastActionTime = 0;
const unsigned long interval = 700;

void setupDoorBell() {
    pinMode(BUZZER_PIN, OUTPUT);
    pinMode(BUTTON_PIN, INPUT_PULLUP);
    digitalWrite(BUZZER_PIN, LOW);
}



void beepBuzzer(int times = 3) {
  for(int i = 0; i < times; i++) {
    digitalWrite(BUZZER_PIN, HIGH);
    delay(180);
    digitalWrite(BUZZER_PIN, LOW);
    delay(120);
  }
}


bool ringDoorBell() {
  if (digitalRead(BUTTON_PIN) == LOW) {
    if (millis() - lastActionTime > interval) {
      beepBuzzer(3);
      lastActionTime = millis();
      return true;
    }
  }
  return false;
}