#include "keypad.h"
#define deltaTime(val) (millis() - (val))

I2CKeyPad keyPad(0x20);
char keypad_layout[19] = "123A456B789C*0#DNF"; // N = NO_KEY, F = FAILED

// Avoid spamming
unsigned long lastKeyPress = 0;
unsigned long keyDelay = 350;

void setupKeypad() {
  Wire.begin();
  
  if (!keyPad.begin()) {
    Serial.print("Cannot connect to Keyboard.\n");
    while(1);
  }

  keyPad.loadKeyMap(keypad_layout);
}

char getKey() {
  if (keyPad.isPressed() && deltaTime(lastKeyPress) > keyDelay) {
    lastKeyPress = millis();
    char ch = keyPad.getChar();
    return ch;
  }
  // Makes the code run faster
  delay(50);
  return 'N';
}