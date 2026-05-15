#include "screen.h"


Adafruit_SSD1306 display(SCREEN_WIDTH, SCREEN_HEIGHT, &Wire, OLED_RESET);


void setupScreen() {
    if(!display.begin(SSD1306_SWITCHCAPVCC, SCREEN_ADDRESS)) {
    Serial.println(F("Khong the ket noi toi man hinh"));
    // for(;;); // Don't proceed, loop forever

    display.display();
    delay(2000); // Pause for 2 seconds

    clearScreen();
  }
}

void screenLoop() {
    display.display();
    delay(1);
}

void clearScreen(){
    display.clearDisplay();
    display.display();
}

void screenPrint(String text, int8_t size, bool doClear) {
    if(doClear) display.clearDisplay();

    display.setTextSize(size);      // Normal 1:1 pixel scale
    display.setTextColor(SSD1306_WHITE); // Draw white text
    // display.setCursor(0, 0);     // Start at top-left corner
    display.cp437(true);         // Use full 256 char 'Code Page 437' font

    // Not all the characters will fit on the display. This is normal.
    // Library will draw what it can and the rest will be clipped.
    for(int16_t i=0; i<text.length(); i++) {
        display.write(text[i]);
    }
    display.display();
}
void screenPrint(String text, int8_t size, int16_t x, int16_t y, bool doClear) {
    if(doClear) display.clearDisplay();

    display.setTextSize(size);      // Normal 1:1 pixel scale
    display.setTextColor(SSD1306_WHITE); // Draw white text
    display.setCursor(x, y);     
    display.cp437(true);         // Use full 256 char 'Code Page 437' font

    // Not all the characters will fit on the display. This is normal.
    // Library will draw what it can and the rest will be clipped.
    for(int16_t i=0; i<text.length(); i++) {
        display.write(text[i]);
    }
    display.display();
}

void setCursor(int16_t x, int16_t y) {
    display.setCursor(x, y);     
    // display.cp437(true);
}


void removeArea(int8_t x, int8_t y,  int8_t w, int8_t h, bool isDisplay) {
    display.fillRect(x, y, w, h, SSD1306_BLACK);
    if (isDisplay) display.display();  
}

void passwordLine(int8_t l) {
    setCursor(0,20);
    display.cp437(true);
    display.setTextSize(2);

    for(int8_t i = 0; i<10;i++) {
        if(i<l) {
            display.setTextColor(SSD1306_WHITE);
            display.print('*');
        } else {
            display.setTextColor(SSD1306_BLACK);
            display.print('*');
        }
    }
    display.setTextColor(SSD1306_WHITE);
    display.display();
}


void textLine(String text) {
    display.fillRect(0, 20, 128, 16, SSD1306_BLACK);
    setCursor(0,20);
    display.cp437(true);
    display.setTextSize(2);
    display.setTextColor(SSD1306_WHITE);
    display.print(text);
    display.display();
}

#define BUFFER_SIZE (SCREEN_WIDTH * SCREEN_HEIGHT / 8)

uint8_t screenBackup[BUFFER_SIZE];

void saveScreenToBuffer() {
  memcpy(screenBackup, display.getBuffer(), BUFFER_SIZE);
}

void restoreScreenFromBuffer() {
  memcpy(display.getBuffer(), screenBackup, BUFFER_SIZE);
  display.display();
}