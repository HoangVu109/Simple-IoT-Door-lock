#ifndef KEYFUNCTIONS_H
#define KEYFUNCTIONS_H

#include <Preferences.h>
#define TOTAL_KEYS  9

struct KeyEntry {
    char type;        // 'p' cho password, 'r' cho RFID
    char value[10];   // Giá trị key (tối đa 9 ký tự + null)
};

KeyEntry getKeyById(int8_t id);

void setupKey();

int8_t isKeyMatched(const String &input);

bool isAdminKeyMatched(const String &input);

int8_t addNewKey(const String &input, char type);

bool deleteKey(int8_t id);

bool haveEmptyKeySlot();

bool updateKey(int8_t index, char newType, const char *newValue);

#endif

