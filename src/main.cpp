#include <Arduino.h>
#include "./modules/keypad.h" 
#include "./modules/servo.h"
#include "./modules/screen.h"
#include "./modules/buzzer.h"
#include "./modules/rfid_reader.h"
#include "./functions/passwordFunctions.h"
#include "./functions/keyFunctions.h"
#include "./functions/connectionFunctions.h"




void setup() {
  Serial.begin(115200);
  setupKeypad();
  setupServo();
  setupScreen();
  setupRFID_Reader();
  clearScreen();
  setupKey();
  setupConnection();
  setupDoorBell();
}



void loop() {
  runConnection();

  char key = getKey();
  // if (key != 'N' && key != 'F') {
  //   Serial.println(String(key));
  // }
  // if (key == 'D') openServo();
  // if (key == 'C') clearScreen();
  if (key == '#') typePassWordFunc();
  // String rfid = readCurrentCardToString();
  // if (rfid!="") Serial.println(rfid);
  
}

