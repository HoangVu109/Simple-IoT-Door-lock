#ifndef RFID_READER_H
#define RFID_READER_H

#include <SPI.h>
#include <MFRC522.h>

#define SS_PIN 5
#define RST_PIN 0

void setupRFID_Reader();

void readCurrentCard();

String readCurrentCardToString();

void printHex(byte *buffer, byte bufferSize);

String HexIdToString(byte *buffer, byte bufferSize);

void wakeUpRFIDReader();

#endif

