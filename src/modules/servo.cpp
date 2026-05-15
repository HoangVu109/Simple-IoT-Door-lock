#include "servo.h"

Servo sg90;


void setupServo(){
    sg90.setPeriodHertz(50); 
    sg90.attach(PIN_SG90, 500, 2400);
    sg90.write(0);
}


void openServo(){
    sg90.write(180);
    Serial.println("Open door");
    delay(5000);
    sg90.write(0);
}