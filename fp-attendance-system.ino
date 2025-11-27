#include "Adafruit_Fingerprint.h"  //fingerprint library header file
#include <EEPROM.h>                //command for storing data
#include <LiquidCrystal_I2C.h>
LiquidCrystal_I2C lcd(0x27, 16, 2);
#include <Wire.h>
#include <RTClib.h>  //library file for DS3231 RTC Module
RTC_DS3231 rtc;

uint8_t id;
Adafruit_Fingerprint finger = Adafruit_Fingerprint(&Serial2);

#define register_back A0
#define delete_ok A1
#define forward A2
#define reverse A3
#define match 5
#define indFinger 7
#define buzzer 5

#define records 10  // 10 for 10 user
long cse21 = 2021330999;
String IP = "192.168.0.119";

int day;

DateTime now;

void setup() {
  Serial.begin(9600);     // Serial Monitor
  Serial1.begin(115200);  // ESP-01 baud rate
  lcd.init();             // initialize the lcd
  lcd.backlight();
  delay(1000);
  lcd.begin(16, 2);
  Serial.begin(9600);

  pinMode(register_back, INPUT_PULLUP);
  pinMode(forward, INPUT_PULLUP);
  pinMode(reverse, INPUT_PULLUP);
  pinMode(delete_ok, INPUT_PULLUP);
  pinMode(match, INPUT_PULLUP);
  pinMode(buzzer, OUTPUT);
  pinMode(indFinger, OUTPUT);
  digitalWrite(buzzer, LOW);

  if (digitalRead(delete_ok) == 0) {
    lcd.clear();
    lcd.print("Please Wait");
    lcd.setCursor(0, 1);
    lcd.print("Reseting.....");
    EEPROM.write(0, 0);
    //finger.emptyDatabase();
    lcd.clear();
    lcd.print("System Reset");
    delay(1000);
  }

  lcd.clear();
  lcd.print(" Smart ");
  lcd.setCursor(0, 1);
  lcd.print("Attendance Syst.");
  delay(2000);
  lcd.clear();
  lcd.print("    cse21 SUST    ");
  lcd.setCursor(0, 1);
  lcd.print("Group: 22 ");
  delay(1000);
  digitalWrite(buzzer, HIGH);
  delay(500);
  digitalWrite(buzzer, LOW);

  finger.begin(57600);
  Serial.begin(9600);
  lcd.clear();
  lcd.print("Finding Module..");
  lcd.setCursor(0, 1);
  delay(2000);

  if (finger.verifyPassword()) {
    Serial.println("Found fingerprint sensor!");
    lcd.clear();
    lcd.print(" Module Found");
    delay(2000);
  } else {
    Serial.println("Did not find fingerprint sensor :(");
    lcd.clear();
    lcd.print("Module Not Found");
    lcd.setCursor(0, 1);
    lcd.print("Check Connections");
    while (1)
      ;
  }

  if (!rtc.begin())
    Serial.println("Couldn't find RTC");
  if (rtc.lostPower()) {
    Serial.println("RTC is NOT running!");
    rtc.adjust(DateTime(2025,2, 24, 4, 41, 0));
  }

  sendCommand("AT", "OK", 2000);
  sendCommand("AT+CWMODE=1", "OK", 2000);
  lcd.clear();
  lcd.print("Connecting WiFi...");
  sendCommand("AT+CWJAP=\"Shopnil-wifi\",\"asdf1234@#$%\"", "OK", 10000);
  lcd.clear();
  lcd.print("WiFi Connected!");
  delay(2000);
  lcd.clear();
  lcd.setCursor(0, 0);
  lcd.print(" Press to ");
  lcd.setCursor(0, 1);
  lcd.print(" Start System");
  delay(2000);
  day = EEPROM.read(0);
  if (day == 0) day++;
  else if (day == 255) day = 1;
  lcd.clear();
  lcd.print("Class Not");
  lcd.setCursor(0, 1);
  lcd.print("Started Yet");
  delay(2000);
  lcd.clear();
  lcd.print("Please Wait");
  delay(1000);
  lcd.clear();
  digitalWrite(indFinger, HIGH);
}

// Loop is starting now..........................
void loop() {
  // Time showing
  now = rtc.now();
  lcd.setCursor(0, 0);
  lcd.print("Time: ");
  lcd.print(now.hour(), DEC);
  lcd.print(':');
  lcd.print(now.minute(), DEC);
  lcd.print(':');
  lcd.print(now.second(), DEC);
  lcd.print(" ");
  lcd.setCursor(0, 1);
  lcd.print("Date: ");
  lcd.print(now.day(), DEC);
  lcd.print('/');
  lcd.print(now.month(), DEC);
  lcd.print('/');
  lcd.print(now.year(), DEC);
  lcd.print(" ");
  delay(500);

  int result = getFingerprintIDez();
  if (result > 0) {
    digitalWrite(indFinger, LOW);
    digitalWrite(buzzer, HIGH);
    delay(100);
    digitalWrite(buzzer, LOW);
    long regi = cse21 + result;
    lcd.clear();
    if (result == 1) {
      lcd.print("Class No.: ");
      lcd.print(day);
      lcd.setCursor(0, 1);
      lcd.print("    Started!    ");
      delay(1000);
      lcd.clear();
      lcd.print("mailing teacher");
      lcd.setCursor(0, 1);
      lcd.print("wait 30s");
      sendAPIRequestForTeacherAccess(IP, 8000, "/teacher-access", "1122");
      lcd.clear();
      lcd.print("Sent Email ");
      lcd.setCursor(0, 1);
      lcd.print("with token");
      delay(6000);
      digitalWrite(indFinger, HIGH);
      day++;
      EEPROM.write(0, day);
      return;
    }
    lcd.print("ID:");
    lcd.print(regi);
    lcd.setCursor(0, 1);
    lcd.print("Please Wait...");
    delay(2000);
    lcd.clear();
    lcd.print("Attendance ");
    lcd.setCursor(0, 1);
    lcd.print("Registering...");
    sendAPIRequest(IP, 8000, "/attendance", String(regi), String(day));  // Api Request
    lcd.clear();
    lcd.print("Attendance ");
    lcd.setCursor(0, 1);
    lcd.print("Registered!");
    delay(1000);
    digitalWrite(indFinger, HIGH);
    lcd.clear();
    return;
  }
  checkKeys();
  delay(300);
}

void checkKeys() {
  if (digitalRead(register_back) == 0) {
    lcd.clear();
    lcd.print("Please Wait");
    delay(1000);
    while (digitalRead(register_back) == 0)
      ;
    Enroll();
  } else if (digitalRead(delete_ok) == 0) {
    lcd.clear();
    lcd.print("Please Wait");
    delay(1000);
    delet();
  }
}

void Enroll() {
  int count = 1;
  lcd.clear();
  lcd.print("Enter Finger ID:");

  while (1) {
    lcd.setCursor(0, 1);
    long regi = count + cse21;
    lcd.print(regi);
    if (digitalRead(forward) == 0) {
      count++;
      if (count > records)
        count = 1;
      delay(500);
    } else if (digitalRead(reverse) == 0) {
      count--;
      if (count < 1)
        count = records;
      delay(500);
    } else if (digitalRead(delete_ok) == 0) {
      id = count;
      getFingerprintEnroll();
      lcd.clear();
      return;
    } else if (digitalRead(register_back) == 0) {
      return;
    }
  }
}

void delet() {
  int count = 1;
  lcd.clear();
  lcd.print("Enter Finger ID");

  while (1) {
    lcd.setCursor(0, 1);
    long regi = count + cse21;
    lcd.print(regi);
    if (digitalRead(forward) == 0) {
      count++;
      if (count > records)
        count = 1;
      delay(500);
    }

    else if (digitalRead(reverse) == 0) {
      count--;
      if (count < 1)
        count = records;
      delay(500);
    } else if (digitalRead(delete_ok) == 0) {
      id = count;
      deleteFingerprint(id);
      lcd.clear();
      return;
    } else if (digitalRead(register_back) == 0) {
      return;
    }
  }
}

uint8_t getFingerprintEnroll() {
  int p = -1;
  lcd.clear();
  lcd.print("finger ID:");
  lcd.print(id);
  lcd.setCursor(0, 1);
  lcd.print("Place Finger");
  delay(2000);
  while (p != FINGERPRINT_OK) {
    p = finger.getImage();
    switch (p) {
      case FINGERPRINT_OK:
        Serial.println("Image taken");
        lcd.clear();
        lcd.print("Image taken");
        break;
      case FINGERPRINT_NOFINGER:
        Serial.println("No Finger");
        lcd.clear();
        lcd.print("No Finger Found");
        break;
      case FINGERPRINT_PACKETRECIEVEERR:
        Serial.println("Communication error");
        lcd.clear();
        lcd.print("Comm Error");
        break;
      case FINGERPRINT_IMAGEFAIL:
        Serial.println("Imaging error");
        lcd.clear();
        lcd.print("Imaging Error");
        break;
      default:
        Serial.println("Unknown error");
        lcd.clear();
        lcd.print("Unknown Error");
        break;
    }
  }

  // OK success!

  p = finger.image2Tz(1);
  switch (p) {
    case FINGERPRINT_OK:
      Serial.println("Image converted");
      lcd.clear();
      lcd.print("Image converted");
      break;
    case FINGERPRINT_IMAGEMESS:
      Serial.println("Image too messy");
      lcd.clear();
      lcd.print("Image too messy");
      return p;
    case FINGERPRINT_PACKETRECIEVEERR:
      Serial.println("Communication error");
      lcd.clear();
      lcd.print("Comm Error");
      return p;
    case FINGERPRINT_FEATUREFAIL:
      Serial.println("Could not find fingerprint features");
      lcd.clear();
      lcd.print("Feature Not Found");
      return p;
    case FINGERPRINT_INVALIDIMAGE:
      Serial.println("Could not find fingerprint features");
      lcd.clear();
      lcd.print("Feature Not Found");
      return p;
    default:
      Serial.println("Unknown error");
      lcd.clear();
      lcd.print("Unknown Error");
      return p;
  }

  Serial.println("Remove finger");
  lcd.clear();
  lcd.print("Remove Finger");
  delay(2000);
  p = 0;
  while (p != FINGERPRINT_NOFINGER) {
    p = finger.getImage();
  }
  Serial.print("ID ");
  Serial.println(id);
  p = -1;
  Serial.println("Place same finger again");
  lcd.clear();
  lcd.print("Place Finger");
  lcd.setCursor(0, 1);
  lcd.print(" Again");
  while (p != FINGERPRINT_OK) {
    p = finger.getImage();
    switch (p) {
      case FINGERPRINT_OK:
        Serial.println("Image taken");
        break;
      case FINGERPRINT_NOFINGER:
        Serial.print(".");
        break;
      case FINGERPRINT_PACKETRECIEVEERR:
        Serial.println("Communication error");
        break;
      case FINGERPRINT_IMAGEFAIL:
        Serial.println("Imaging error");
        break;
      default:
        Serial.println("Unknown error");
        return;
    }
  }

  // OK success!

  p = finger.image2Tz(2);

  switch (p) {
    case FINGERPRINT_OK:
      Serial.println("Image converted");
      break;
    case FINGERPRINT_IMAGEMESS:
      Serial.println("Image too messy");
      return p;
    case FINGERPRINT_PACKETRECIEVEERR:
      Serial.println("Communication error");
      return p;
    case FINGERPRINT_FEATUREFAIL:
      Serial.println("Could not find fingerprint features");
      return p;
    case FINGERPRINT_INVALIDIMAGE:
      Serial.println("Could not find fingerprint features");
      return p;
    default:
      Serial.println("Unknown error");
      return p;
  }

  // OK converted!
  Serial.print("Creating model for #");
  Serial.println(id);

  p = finger.createModel();
  if (p == FINGERPRINT_OK) {
    Serial.println("Prints matched!");
  } else if (p == FINGERPRINT_PACKETRECIEVEERR) {
    Serial.println("Communication error");
    return p;
  } else if (p == FINGERPRINT_ENROLLMISMATCH) {
    Serial.println("Fingerprints did not match");
    return p;
  } else {
    Serial.println("Unknown error");
    return p;
  }

  Serial.print("ID ");
  Serial.println(id);
  p = finger.storeModel(id);
  if (p == FINGERPRINT_OK) {
    Serial.println("Stored!");
    lcd.clear();
    lcd.print(" Finger Stored!");
    delay(2000);
  } else if (p == FINGERPRINT_PACKETRECIEVEERR) {
    Serial.println("Communication error");
    return p;
  } else if (p == FINGERPRINT_BADLOCATION) {
    Serial.println("Could not store in that location");
    return p;
  } else if (p == FINGERPRINT_FLASHERR) {
    Serial.println("Error writing to flash");
    return p;
  } else {
    Serial.println("Unknown error");
    return p;
  }
}

int getFingerprintIDez() {
  uint8_t p = finger.getImage();

  if (p != FINGERPRINT_OK)
    return -1;

  p = finger.image2Tz();
  if (p != FINGERPRINT_OK)
    return -1;

  p = finger.fingerFastSearch();
  if (p != FINGERPRINT_OK) {
    lcd.clear();
    lcd.print("Finger Not Found");
    lcd.setCursor(0, 1);
    lcd.print("Try Later");
    delay(2000);
    lcd.clear();
    return -1;
  }
  // found a match!
  Serial.print("Found ID #");
  Serial.print(finger.fingerID);
  return finger.fingerID;
}

uint8_t deleteFingerprint(uint8_t id) {
  uint8_t p = -1;
  lcd.clear();
  lcd.print("Please wait");
  p = finger.deleteModel(id);
  if (p == FINGERPRINT_OK) {
    Serial.println("Deleted!");
    lcd.clear();
    lcd.print("Finger Deleted");
    lcd.setCursor(0, 1);
    lcd.print("Successfully");
    delay(1000);
  }

  else {
    Serial.print("Something Wrong");
    lcd.clear();
    lcd.print("Something Wrong");
    lcd.setCursor(0, 1);
    lcd.print("Try Again Later");
    delay(2000);
    return p;
  }
}

////// Web part........................................................

bool sendCommand(String command, String expected, int timeout) {
  Serial.print("Sending: ");
  Serial.println(command);

  Serial1.write(command.c_str(), command.length());  // Send command
  Serial1.write("\r\n");                             // Send newline

  long int time = millis();
  String response = "";

  while ((millis() - time) < timeout) {
    while (Serial1.available()) {
      char c = Serial1.read();  // Read each byte from ESP
      response += c;
    }
    if (response.indexOf(expected) != -1) {
      Serial.println("Success!");
      return true;
    }
  }

  Serial.println("Failed.");
  Serial.print("Response: ");
  Serial.println(response);
}
void sendAPIRequestForTeacherAccess(String server, int port, String path, String teacherId) {
  sendCommand("AT+CIPSTART=\"TCP\",\"" + server + "\"," + String(port), "OK", 3000);

  String jsonBody = "{\"teacher_id\":\"" + teacherId + "\"}";
  String request = "POST " + path + " HTTP/1.1\r\n"
                   "Host: " + server + "\r\n"
                   "Content-Type: application/json\r\n"
                   "Content-Length: " + String(jsonBody.length()) + "\r\n\r\n" +
                   jsonBody;

  sendCommand("AT+CIPSEND=" + String(request.length()), ">", 2000);
  Serial1.write(request.c_str(), request.length());

  // ---- wait for response (up to 7s) ----
  unsigned long start = millis();
  while (millis() - start < 30000) {
    if (Serial1.available()) {
      String resp = Serial1.readString();
      Serial.println(resp);
      break;
    }
  }
  delay(30000); 
  sendCommand("AT+CIPCLOSE", "OK", 1000);
}


void sendAPIRequest(String server, int port, String path, String regNo, String classId) {
  sendCommand("AT+CIPSTART=\"TCP\",\"" + server + "\"," + String(port), "OK", 3000);

  String jsonBody = "{\"student_id\":\"" + regNo + "\",\"class_id\":\"" + classId + "\"}";
  String request = "POST " + path + " HTTP/1.1\r\n"
                                    "Host: "
                   + server + "\r\n"
                              "Content-Type: application/json\r\n"
                              "Content-Length: "
                   + String(jsonBody.length()) + "\r\n\r\n"
                   + jsonBody;

  sendCommand("AT+CIPSEND=" + String(request.length()), ">", 2000);
  Serial1.write(request.c_str(), request.length());
  delay(4000);

  sendCommand("AT+CIPCLOSE", "OK", 1000);
}