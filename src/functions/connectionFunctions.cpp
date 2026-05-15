#include "./connectionFunctions.h"

#define BLYNK_TEMPLATE_ID "TMPL6zn5c48qN"
#define BLYNK_TEMPLATE_NAME "Khoa Cua"
#define BLYNK_AUTH_TOKEN "zOYSkPgiULweP8tsxSRAgob-p4f7a_wy"                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                           

#include <BlynkSimpleEsp32.h>
#include "connectionFunctions.h"


#define blynk_led_pin 12


bool isWifiConnected = false;
bool isBlynkConnected = false;
unsigned long lastConnectionCheck = 0;
const unsigned long connectionCheckInterval = 5000;

void wifiInfoConfig() {
  WiFi.mode(WIFI_AP_STA);        // Quan trọng: phải AP+STA khi mở portal
  WiFiManager wm;

  wm.setConfigPortalTimeout(180);   // 3 phút
  wm.setDebugOutput(true);          // Bật debug để dễ xem lỗi

  Serial.println("Đang mở Config Portal: Khoa Cua");

  // startConfigPortal trả về true nếu người dùng đã lưu WiFi
  if (wm.startConfigPortal("Khoa Cua")) {
    Serial.println("Người dùng đã lưu thông tin WiFi thành công!");

    // Cách lấy SSID/Pass an toàn nhất sau khi lưu
    String ssid = wm.getWiFiSSID(true);   // true = force read from storage
    String pass = wm.getWiFiPass(true);

    Serial.print("SSID đã lưu: ");
    Serial.println(ssid);

    if (ssid.length() > 0) {
      Serial.println("Kết nối với WiFi mới...");
      WiFi.begin(ssid.c_str(), pass.c_str());

      int attempt = 0;
      while (WiFi.status() != WL_CONNECTED && attempt < 30) {
        delay(500);
        Serial.print(".");
        attempt++;
      }

      if (WiFi.status() == WL_CONNECTED) {
        Serial.println("\nKết nối WiFi thành công!");
        Serial.print("IP: ");
        Serial.println(WiFi.localIP());
        isWifiConnected = true;
      } else {
        Serial.println("\nLưu thành công nhưng kết nối thất bại. Kiểm tra mật khẩu.");
        isWifiConnected = false;
      }
    }
  } 
  else {
    Serial.println("Config Portal timeout hoặc người dùng thoát mà chưa lưu.");
    isWifiConnected = false;
  }
}


void setupWifi() {
  WiFi.mode(WIFI_STA);
  WiFiManager wm;

  if (!wm.getWiFiIsSaved()) {
    Serial.println("Chưa có thông tin WiFi. Hãy chạy chế độ cấu hình trước.");
    isWifiConnected = false;
    setLed(WIFI_PIN,isWifiConnected);
    return;
  }

  String ssid = wm.getWiFiSSID(true);
  String password = wm.getWiFiPass(true);
  if (ssid.length() == 0) {
    Serial.println("Lỗi: Không thể đọc SSID từ bộ nhớ.");
    isWifiConnected = false;
    setLed(WIFI_PIN,isWifiConnected);
    return;
  }

  Serial.print("Đang kết nối WiFi với SSID: ");
  Serial.println(ssid);
  WiFi.begin(ssid.c_str(), password.c_str());

  int attempts = 0;
  while (WiFi.status() != WL_CONNECTED && attempts < 30) {
    delay(500);
    Serial.print(".");
    attempts++;
  }
  Serial.println();

  if (WiFi.status() != WL_CONNECTED) {
    Serial.println("Kết nối WiFi thất bại với thông tin đã lưu.");
    isWifiConnected = false;
    setLed(WIFI_PIN,isWifiConnected);
    return;
  }
  isWifiConnected = true;
  setLed(WIFI_PIN,isWifiConnected);
  Serial.println("Kết nối WiFi thành công!");
  Serial.print("Địa chỉ IP: ");
  Serial.println(WiFi.localIP());
}

void setupBlynk() {
  if(!isWifiConnected) {
    isBlynkConnected = false;
    setLed(BLYNK_PIN,isBlynkConnected);
    Serial.println("Kết nối Blynk thất bại. Kiểm tra lại kết nối wifi.");
    return;
  }
  Blynk.config(BLYNK_AUTH_TOKEN);
  if (Blynk.connect()) {
    isBlynkConnected = true;
    setLed(BLYNK_PIN,isBlynkConnected);
    Serial.println("Kết nối Blynk thành công!");
  } else {
    isBlynkConnected = false;
    setLed(BLYNK_PIN,isBlynkConnected);
    Serial.println("Kết nối Blynk thất bại. Kiểm tra lại Auth Token.");
  }
}

// void setupLed() {
//   pinMode(WIFI_PIN, OUTPUT);
//   pinMode(BLYNK_PIN, OUTPUT);
//   digitalWrite(WIFI_PIN,LOW);
//   digitalWrite(BLYNK_PIN,LOW);
// }



void setupConnection() {
  // setupLed();
  setupWifi();
  setupBlynk();
}

void setLed(int8_t pin, bool b) {
  if(b) digitalWrite(pin,HIGH);
  else digitalWrite(pin,LOW);
}


void runConnection() {
  bool db = ringDoorBell();
  // checkConnection();
  if(!isWifiConnected) return;
    Blynk.run();
    if(db) blynkBellNoti("Someone ring the doorbell");
}


BLYNK_WRITE(V0) {
    int buttonState = param.asInt();

    if (buttonState == 1) {
      saveScreenToBuffer();
      clearScreen();
      screenPrint("Id: Blynk",1,35,0,false);
      screenPrint("DA MO KHOA",2,0,20,false);
      openServo();
      clearScreen();
      restoreScreenFromBuffer();
    }
}

void blynkOpenNoti(String msg) {
  if(!isBlynkConnected) return;
  Blynk.logEvent("mo_cua_noti",msg);
  Serial.println("sent event");
}

void blynkBellNoti(String msg) {
  if(!isBlynkConnected) return;
  Blynk.logEvent("chuong_noti",msg);
  Serial.println("sent event");
}