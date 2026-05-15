#include <Preferences.h>
#include "keyFunctions.h"

Preferences preferences;

KeyEntry keys[TOTAL_KEYS];

KeyEntry getKeyById(int8_t id) {
    return keys[id];
}

// Hàm lưu toàn bộ mảng keys vào bộ nhớ NVS
void saveAllKeys() {
    preferences.begin("my_keys", false);
    preferences.putBytes("key_list", keys, sizeof(keys));
    preferences.end();
    Serial.println("Saved keys to NVS!");
}

void loadAllKeys() {
    preferences.begin("my_keys", true);
    size_t sz = preferences.getBytesLength("key_list");
    
    if (sz == sizeof(keys)) {
        preferences.getBytes("key_list", keys, sz);
        Serial.println("Loaded keys from NVS.");
    } 
    else {
        Serial.println("No key list found in NVS. Initializing default keys.");
        memset(keys, 0, sizeof(keys));
        keys[0].type = 'p'; strcpy(keys[0].value, "0000");
        keys[1].type = '-'; strcpy(keys[1].value, "");
        keys[2].type = '-'; strcpy(keys[2].value, "");
        keys[3].type = '-'; strcpy(keys[3].value, "");
        keys[4].type = '-'; strcpy(keys[4].value, "");
        keys[5].type = '-'; strcpy(keys[5].value, "");
        keys[6].type = '-'; strcpy(keys[6].value, "");
        keys[7].type = '-'; strcpy(keys[7].value, "");
        keys[8].type = '-'; strcpy(keys[8].value, "");
        // Lưu mảng vừa khởi tạo xuống NVS
        preferences.end();
        saveAllKeys();  
    }
    if (sz == sizeof(keys)) {
        preferences.end();
    }
}

void setupKey() {

    loadAllKeys();
    
    // Serial.println("Current keys in memory:");
    // for (int i = 0; i < TOTAL_KEYS; i++) {
    //     if (keys[i].type != 0) { // Chỉ in key đã được thiết lập
    //         Serial.printf("Key[%d]: Type=%c, Value=%s\n", i, keys[i].type, keys[i].value);
    //     }
    // }
}


int8_t isKeyMatched(const String &input) {
    for (int i = 0; i < TOTAL_KEYS; i++) {
        if (keys[i].type != '-') { 
            if (strcmp(keys[i].value, input.c_str()) == 0) {
                return i;
            }
        }
    }
    return -1;
}


bool isAdminKeyMatched(const String &input) {
    if (strcmp(keys[0].value, input.c_str()) == 0) {
        return true;
    }
    return false;
}

int8_t addNewKey(const String &input, char type) {
    for (int i = 0; i < TOTAL_KEYS; i++) {
        if (keys[i].type == '-') {
            if(updateKey(i,type,input.c_str())) return i;
            else return -1;
        }
    }
    return -1;
}

bool deleteKey(int8_t id) {
    if(id<=0 || id >= TOTAL_KEYS) return false;
    keys[id].type = '-';
    strncpy(keys[id].value, "", 9);
    keys[id].value[9] = '\0'; 
    
    saveAllKeys();
    return true;
}


bool updateKey(int8_t index, char newType, const char* newValue) {
    if (index < 0 || index >= TOTAL_KEYS) return false;
    if (index == 0 && newType != 'p') return false;
    keys[index].type = newType;
    strncpy(keys[index].value, newValue, 9);
    keys[index].value[9] = '\0'; 
    
    saveAllKeys();
    return true;
}

bool haveEmptyKeySlot() {
    for (int i = 0; i < TOTAL_KEYS; i++) {
        if (keys[i].type == '-') return true;
    }
    return false;
}