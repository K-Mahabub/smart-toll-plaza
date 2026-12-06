#include <SPI.h>
#include <MFRC522.h>
#include <Wire.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SH110X.h>

/* ====== RFID Pins ====== */
#define SS_PIN 10
#define RST_PIN 9

MFRC522 rfid(SS_PIN, RST_PIN);

/* ====== OLED ====== */
#define SCREEN_WIDTH 128
#define SCREEN_HEIGHT 64
Adafruit_SH1106G display(SCREEN_WIDTH, SCREEN_HEIGHT, &Wire, -1);

/* ====== User Account ====== */
struct User {
  const char* name;
  const char* rfid;
  const char* phone;
  int balance;
};

User users[] = {
  {"Mahabub", "D7:85:1D:03", "01XXXXXXXXX", 1000},
  {"Nahid",   "CA:A0:90:02", "01XXXXXXXXX", 1200},
  {"Kawsar",  "16:0D:90:02", "01XXXXXXXXX", 1500}
};

const int USER_COUNT = sizeof(users) / sizeof(users[0]);

/* ====== Variables ====== */
String cardUID = "";

void setup() {
  Serial.begin(9600);
  SPI.begin();
  rfid.PCD_Init();

  Wire.begin();
  display.begin(0x3C, true);
  display.clearDisplay();
  display.setTextSize(1);
  display.setTextColor(SH110X_WHITE);

  display.setCursor(0, 0);
  display.println("RFID Ready...");
  display.display();
}

void loop() {


  /* ====== Wait for card ====== */
  if (!rfid.PICC_IsNewCardPresent()) return;
  if (!rfid.PICC_ReadCardSerial()) return;

  /* ====== Read UID properly ====== */
  cardUID = "";
  for (byte i = 0; i < rfid.uid.size; i++) {
    if (rfid.uid.uidByte[i] < 0x10) cardUID += "0";  // FIX
    cardUID += String(rfid.uid.uidByte[i], HEX);
    if (i < rfid.uid.size - 1) cardUID += ":";
  }
  cardUID.toUpperCase();

  rfid.PICC_HaltA();
  rfid.PCD_StopCrypto1();

  // Serial.println(cardUID);

  /* ====== Find user ====== */
  bool found = false;

  for (int i = 0; i < USER_COUNT; i++) {


    if (strcmp(cardUID.c_str(), users[i].rfid) == 0) {
      
      display.clearDisplay();
      display.setCursor(0, 0);

      display.print("Name: ");
      display.println(users[i].name);

      display.print("Phone: ");
      display.println(users[i].phone);

      display.print("Balance: ");
      display.println(users[i].balance);

      display.display();

      found = true;
      break;
    }
  }

  /* ====== Unknown card ====== */
  if (!found) {
    display.clearDisplay();
    display.setCursor(0, 0);
    display.println("Unknown Card");
    display.println(cardUID);
    display.display();
  }

  delay(1500);  // readability & debounce
}

