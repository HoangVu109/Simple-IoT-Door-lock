// keypad.h
#ifndef KEYPAD_H
#define KEYPAD_H

#include <Arduino.h>
#include <I2CKeyPad.h>
#include <Wire.h>


void setupKeypad();
char getKey();

#endif