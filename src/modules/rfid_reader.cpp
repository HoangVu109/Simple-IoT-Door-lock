#include "./rfid_reader.h"
#include "rfid_reader.h"


MFRC522 rfid(SS_PIN, RST_PIN);
byte nuidPICC[4];

void setupRFID_Reader() {
    SPI.begin(); // Init SPI bus
    rfid.PCD_Init(); // Init MFRC522 
    Serial.println(F("Ket noi toi RFID Reader."));
}


void readCurrentCard() {
    if ( ! rfid.PICC_IsNewCardPresent())
    return;

    // Verify if the NUID has been readed
    if ( ! rfid.PICC_ReadCardSerial())
        return;

    Serial.print(F("PICC type: "));
    MFRC522::PICC_Type piccType = rfid.PICC_GetType(rfid.uid.sak);
    Serial.println(rfid.PICC_GetTypeName(piccType));

    // Check is the PICC of Classic MIFARE type
    if (piccType != MFRC522::PICC_TYPE_MIFARE_MINI &&  
        piccType != MFRC522::PICC_TYPE_MIFARE_1K &&
        piccType != MFRC522::PICC_TYPE_MIFARE_4K) {
        Serial.println(F("Your tag is not of type MIFARE Classic."));
        return;
      }

      Serial.println(F("The NUID tag is:"));
      Serial.print(F("In hex: "));
      printHex(rfid.uid.uidByte, rfid.uid.size);
      Serial.println();    
}

String readCurrentCardToString() {
    if ( ! rfid.PICC_IsNewCardPresent())
    return "";

    // Verify if the NUID has been readed
    if ( ! rfid.PICC_ReadCardSerial())
        return "";

    MFRC522::PICC_Type piccType = rfid.PICC_GetType(rfid.uid.sak);

    if (piccType != MFRC522::PICC_TYPE_MIFARE_MINI &&  
        piccType != MFRC522::PICC_TYPE_MIFARE_1K &&
        piccType != MFRC522::PICC_TYPE_MIFARE_4K) {
        Serial.println(F("Your tag is not of type MIFARE Classic."));
        return "";
      }

      return HexIdToString(rfid.uid.uidByte, rfid.uid.size);
}

void printHex(byte *buffer, byte bufferSize) {
  for (byte i = 0; i < bufferSize; i++) {
    Serial.print(buffer[i] < 0x10 ? " 0" : " ");
    Serial.print(buffer[i], HEX);
  }
}

String HexIdToString(byte *buffer, byte bufferSize) {
  String result = "";
  for (byte i = 0; i < bufferSize; i++) {
    if (buffer[i] < 0x10) result += '0';
    result += String(buffer[i], HEX);
  }
  return result;
}

void wakeUpRFIDReader() {
  rfid.PCD_SoftPowerUp();
  rfid.PCD_Init();
}