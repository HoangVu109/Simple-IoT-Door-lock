#include "passwordFunctions.h"


void printAdminModePWScreen();

void printPWModeScreen();
void printAdminModeScreen();

void notiScreen(String notiText);

void notiScreen(String notiText, String upperText);

void unlock(int8_t id);

int8_t checkPw(String pw);

bool checkAdminPw(String pw);

void adminModeScreen();

void keyListScreen();

void addKeyScreen();

void addPwScreen();

void addRFIDScreen();

void deleteScreen();

void changeAdminPWScreen();

void printAdvancedSettingScreen();

void advancedSettingScreen();

void checkBlynkCall();

void typePassWordFunc() {


    printPWModeScreen();

    
    String input = "";
    // setCursor(0,16,1);
    // screenPrint("*********",2,0,20,false);
    bool adminFlag1 = false;
    bool adminFlag2 = false;
    while(true) {
        checkBlynkCall();
        wakeUpRFIDReader();
        String crTag = readCurrentCardToString();
        if(!crTag.isEmpty()) {
            Serial.println(crTag);
            int8_t rs = checkPw(crTag);
            if(rs!=-1) {
                unlock(rs);
                break;
            } else {
                notiScreen("SAI THE!");
                delay(2000);
                printPWModeScreen();
                
            }
        }

        char c = getKey();
        if (c=='N') {
            continue;
        }       


        if (!adminFlag1 && !adminFlag2) {
            if (c == 'A') {
                adminFlag1 = true;
            }
        } else if (adminFlag1 && !adminFlag2) {
            if (c == 'D') {
                adminFlag2 = true;
            } else if(c != 'A') {
                adminFlag1 = false;
            }
        } else if (adminFlag1 && adminFlag2) {
            if (c != '#') {
                adminFlag1 = false;
                adminFlag2 = false;
            }
        }
            
            
        if(c == '*') {
            if(input.length() <= 0) {
                clearScreen();
                break;
            } else {
                input.remove(input.length() - 1);
                passwordLine(input.length());
            }
        } 

        if (c >= '0' && c <= '9') {
            if (input.length()<9) {
                input+=c;
                passwordLine(input.length());
            }
        }

        if(c=='#') {
            if(adminFlag1 && adminFlag2) {
                adminPassFunc();
                return;
            }
            int8_t rs = checkPw(input);
            if(rs!=-1) {
                unlock(rs);
                break;
            } else {
                notiScreen("SAI MK");
                delay(2000);
                input = "";
                printPWModeScreen();
                
            }
        }
        Serial.println(String(adminFlag1) + "   " + String(adminFlag2));
        delay(100);
    }
}
void adminPassFunc() {
    printAdminModePWScreen();
    String input = "";
       while(true) {
        checkBlynkCall();
        char c = getKey();

        if(c == '*') {
            if(input.length() <= 0) {
                clearScreen();
                break;
            } else {
                input.remove(input.length() - 1);
                passwordLine(input.length());
            }
        } 

        if (c >= '0' && c <= '9') {
            if (input.length()<9) {
                input+=c;
                passwordLine(input.length());
            }
        }

        if(c=='#') {
            if(checkAdminPw(input)) {
                adminModeScreen();
                break;
            } else {
                notiScreen("SAI MK");
                delay(2000);
                input = "";
                printAdminModePWScreen();
            }

        }
    }
}



void printAdminModePWScreen() {
    screenPrint("Admin Mode ",2,0,0,true);
    screenPrint("* -> Xoa",1,0,48,false);
    screenPrint("# -> Enter",1,0,57,false);
}
void printPWModeScreen() {
    screenPrint("Mat khau: ",2,0,0,true);
    screenPrint("* -> Xoa",1,0,48,false);
    screenPrint("# -> Enter",1,0,57,false);
}


void adminModeScreen() {
    printAdminModeScreen();
    while(true) {
        checkBlynkCall();
        char c = getKey();

        if(c == 'A') {
            keyListScreen();
            printAdminModeScreen();
        }
        if(c == 'B') {
            if(haveEmptyKeySlot()) {
                addKeyScreen();
                printAdminModeScreen();
            } else {
                notiScreen("Het slot");
                delay(2000);
                printAdminModeScreen();
            }
        }

        if(c == 'C') {
            deleteScreen();
            printAdminModeScreen();
        }

        if(c == 'D') {
            // changeAdminPWScreen();
            advancedSettingScreen();
            printAdminModeScreen();
        }


        if(c=='*') {
            clearScreen();
            break;
        }
    }
}


void keyListScreen() {
    screenPrint("Danh sach",2,0,0,true);
    String keyTypes[TOTAL_KEYS];
    keyTypes[0]="ad";
    for(int8_t i = 1; i < TOTAL_KEYS; i++) {
        char type = getKeyById(i).type;
        if (type=='p') keyTypes[i]="pw";
        if (type=='r') keyTypes[i]="rf";
        if (type=='-') keyTypes[i]="--";
    }
    String titleLine = "Id|     Id|     Id|   ";
    String line1     = "00|ad   03|"+keyTypes[3]+   "   06|" + keyTypes[6];
    String line2     = "01|"+keyTypes[1]+   "   04|"+keyTypes[4]+   "   07|" + keyTypes[7];
    String line3     = "02|"+keyTypes[2]+   "   05|"+keyTypes[5]+   "   08|" + keyTypes[8];
    
    screenPrint(titleLine,1,0,19,false);
    screenPrint(line1,1,0,30,false);
    screenPrint(line2,1,0,39,false);
    screenPrint(line3,1,0,48,false);
    screenPrint("* -> Quay lai",1,0,57,false);
    while(true) {
        checkBlynkCall();
        char c = getKey();

        if(c=='*') {
            break;
        }
    }

}


void printAdminModeScreen(){
    screenPrint("Admin Mode",2,0,0,true);
    screenPrint("A -> Danh sach Key",1,0,21,false);
    screenPrint("B -> Them Key",1,0,30,false);
    screenPrint("C -> Xoa Key",1,0,39,false);
    screenPrint("D -> Nang Cao",1,0,48,false);
    screenPrint("* -> Thoat",1,0,57,false);
}

void notiScreen(String notiText) {
    clearScreen();
    screenPrint(notiText,2,0,20,false);
}

void notiScreen(String notiText, String upperText) {
    clearScreen();
    screenPrint(upperText,1,35,0,false);
    screenPrint(notiText,2,0,20,false);
}

void unlock(int8_t id) {
    clearScreen();
    notiScreen("DA MO KHOA", "Key Id: 0"+String(id));
    blynkOpenNoti("ID 0" + String(id)+ " opened the door");
    openServo();
    clearScreen();
}

int8_t checkPw(String pw){
    return isKeyMatched(pw);
    
}
bool checkAdminPw(String pw){
    return isAdminKeyMatched(pw);
}

void printKeyScreen() {
    screenPrint("Them Key",2,0,0,true);
    screenPrint("A -> Mat khau",1,0,21,false);
    screenPrint("B -> The RFID",1,0,30,false);
    screenPrint("* -> Thoat",1,0,57,false);
}


void addKeyScreen(){
    printKeyScreen();

    while(true) {
        checkBlynkCall();
        char c = getKey();

        if(c == 'A') {
            addPwScreen();
            break;
        }
        if(c == 'B') {
            addRFIDScreen();
            break;
        }
        if(c=='*') {
            clearScreen();
            break;
        }
    }
}

void addPwScreen() {
    screenPrint("MK moi:",2,0,0,true);
    screenPrint("* -> Xoa",1,0,48,false);
    screenPrint("# -> Enter",1,0,57,false);
    String input = "";
    while(true) {
        checkBlynkCall();
        char c = getKey();

        if(c == '*') {
            if(input.length() <= 0) {
                clearScreen();
                break;
            } else {
                input.remove(input.length() - 1);
                passwordLine(input.length());
            }
        } 

        if (c >= '0' && c <= '9') {
            if (input.length()<9) {
                input+=c;
                passwordLine(input.length());
            }
        }

        if(c=='#') {
            if (checkPw(input)!=-1) {
                notiScreen("Key da ton tai!");
                delay(2000);
                input = "";
                screenPrint("MK moi:",2,0,0,true);
                screenPrint("* -> Xoa",1,0,48,false);
                screenPrint("# -> Enter",1,0,57,false);
            } else {
                int8_t res = addNewKey(input,'p');
                notiScreen("DA THEM KEY", "Key Id: 0"+String(res));
                delay(2000);
                break;
            }
        }

    }
}

void addRFIDScreen() {
    screenPrint("Quet the:",2,0,0,true);
    screenPrint("* -> Xoa",1,0,48,false);
    screenPrint("# -> Enter",1,0,57,false);
    wakeUpRFIDReader();
    while(true) {
        checkBlynkCall();
        char c = getKey();
        String crTag = readCurrentCardToString();
        if(!crTag.isEmpty()) {
            if(checkPw(crTag)!=-1) {
                screenPrint("Key da\nton tai!",2,0,0,true);
                delay(2000);
                screenPrint("Quet the:",2,0,0,true);
                screenPrint("* -> Xoa",1,0,48,false);
                screenPrint("# -> Enter",1,0,57,false);
            }else {
                int8_t res = addNewKey(crTag,'r');
                notiScreen("DA THEM \nKEY", "Key Id: 0"+String(res));
                delay(2000);
                break;
            }
        }

        if(c == '*') {
            clearScreen();
            break;
        } 
    }
}


void deleteScreen() {
    screenPrint("Xoa Key:",2,0,0,true);
    screenPrint("* -> Xoa",1,0,48,false);
    screenPrint("# -> Enter",1,0,57,false);
    String input = "";
    while(true) {
        checkBlynkCall();
        char c = getKey();

        if(c == '*') {
            if(input.length() <= 0) {
                clearScreen();
                break;
            } else {
                input.remove(input.length() - 1);
                // passwordLine(input.length());
                textLine(input);
            }
        } 

        if (c >= '0' && c <= '9') {
            if (input.length()<2) {
                input+=c;
                // passwordLine(input.length());
                textLine(input);
            }
        }

        if(c=='#') {
            if(input.isEmpty()) continue;
            int8_t id = input.toInt();
            if (id==0) {
                screenPrint("Khong the xoa \nKey Admin",2,0,0,true);
                delay(2000);
                input = "";
                screenPrint("Xoa Key:",2,0,0,true);
                screenPrint("* -> Xoa",1,0,48,false);
                screenPrint("# -> Enter",1,0,57,false);
            } else if(id>=TOTAL_KEYS || getKeyById(id).type=='-')
            {
                screenPrint("Key khong ton tai",2,0,0,true);
                delay(2000);
                input = "";
                screenPrint("Xoa Key:",2,0,0,true);
                screenPrint("* -> Xoa",1,0,48,false);
                screenPrint("# -> Enter",1,0,57,false);
            } else{
                deleteKey(id);
                notiScreen("DA XOA \nKEY!", "Key Id: 0"+String(id));
                delay(2000);
                break;
            }
        }
    }
}

void changeAdminPWScreen() {
    screenPrint("Admin Key:",2,0,0,true);
    screenPrint("* -> Xoa",1,0,48,false);
    screenPrint("# -> Enter",1,0,57,false);
    bool endFlag = false;
    String secondInput = "";
    String input = "";
    while(true) {
        checkBlynkCall();
        char c = getKey();

        if(c == '*') {
            if(input.length() <= 0) {
                clearScreen();
                break;
            } else {
                input.remove(input.length() - 1);
                passwordLine(input.length());
            }
        } 

        if (c >= '0' && c <= '9') {
            if (input.length()<9) {
                input+=c;
                passwordLine(input.length());
            }
        }

        if(c=='#') {
            if(input.isEmpty()) continue;
            if (checkPw(input)!=-1) {
                notiScreen("Key da ton tai!");
                delay(2000);
                input = "";
                screenPrint("Admin Key:",2,0,0,true);
                screenPrint("* -> Xoa",1,0,48,false);
                screenPrint("# -> Enter",1,0,57,false);
            } else {
                screenPrint("Nhap lai:",2,0,0,true);
                screenPrint("* -> Xoa",1,0,48,false);
                screenPrint("# -> Enter",1,0,57,false);
                while(true) {
                    checkBlynkCall();
                    char c1 = getKey();
                    if(c1 == '*') {
                        if(secondInput.length() <= 0) {
                            clearScreen();
                            break;
                        } else {
                            secondInput.remove(secondInput.length() - 1);
                            passwordLine(secondInput.length());
                        }
                    } 
                    if (c1 >= '0' && c1 <= '9') {
                        if (secondInput.length()<9) {
                            secondInput+=c1;
                            passwordLine(secondInput.length());
                        }
                    }

                    if(c1=='#') {
                        if(secondInput.isEmpty()) continue;
                        if(secondInput.equals(input)) {
                            updateKey(0,'p',input.c_str());
                            notiScreen("DA DOI\nADMIN KEY", "Admin Key");
                            endFlag=true;
                            delay(2000);
                            break;
                        } else {
                            notiScreen("Nhap lai \nkhong khop");
                            delay(2000);
                            secondInput = "";
                            screenPrint("Nhap lai:",2,0,0,true);
                            screenPrint("* -> Xoa",1,0,48,false);
                            screenPrint("# -> Enter",1,0,57,false);
                        }
                    }
                }
                
                if(endFlag) break;
                else {
                    screenPrint("Admin Key:",2,0,0,true);
                    screenPrint("* -> Xoa",1,0,48,false);
                    screenPrint("# -> Enter",1,0,57,false);
                    input = "";
                    secondInput ="";
                }
            }
        }

    }
}


void printAdvancedSettingScreen(){
    screenPrint("Nang cao",2,0,0,true);
    screenPrint("A -> Doi MK Admin",1,0,21,false);
    screenPrint("B -> Wifi",1,0,30,false);
    screenPrint("* -> Thoat",1,0,57,false);
}

void advancedSettingScreen() {
    printAdvancedSettingScreen();

    while(true) {
        checkBlynkCall();
        char c = getKey();

        if(c == 'A') {
            changeAdminPWScreen();
            printAdvancedSettingScreen();
        }
        if(c == 'B') {
            screenPrint("Wifi",2,0,0,true);
            screenPrint("Dang cai dat...",1,0,21,false);
            wifiInfoConfig();
            setupConnection();
            printAdvancedSettingScreen();
        }


        if(c=='*') {
            clearScreen();
            break;
        }
    }
}


void checkBlynkCall() {
    runConnection();
}