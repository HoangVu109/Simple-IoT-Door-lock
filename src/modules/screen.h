#ifndef SCREEN_H
#define SCREEN_H


// #include <SPI.h>
#include <Wire.h>
// #include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>

#define SCREEN_WIDTH 128 // OLED display width, in pixels
#define SCREEN_HEIGHT 64 // OLED display height, in pixels

#define OLED_RESET     -1 
#define SCREEN_ADDRESS 0x3C


void setupScreen();

void screenLoop();

void clearScreen();

void screenPrint(String text, int8_t size, bool doClear);

void screenPrint(String text, int8_t size, int16_t x, int16_t y, bool doClear);

void setCursor(int16_t x, int16_t y);

void removeArea(int8_t x, int8_t y, int8_t w, int8_t h, bool isDisplay);

void passwordLine(int8_t l);

void textLine(String text);

void saveScreenToBuffer();

void restoreScreenFromBuffer();

#endif

