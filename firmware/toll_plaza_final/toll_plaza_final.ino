#include <SPI.h>
#include <MFRC522.h>
#include <Wire.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SH110X.h>
#include <Servo.h>
#include <avr/pgmspace.h>
#include <EEPROM.h>

/* ====== RFID Pins ====== */
#define SS_PIN 10
#define RST_PIN 9

MFRC522 rfid(SS_PIN, RST_PIN);

/* ====== OLED ====== */
#define SCREEN_WIDTH 128
#define SCREEN_HEIGHT 64
Adafruit_SH1106G display(SCREEN_WIDTH, SCREEN_HEIGHT, &Wire, -1);

/* ====== Servo ====== */
#define SERVO_PIN 6
Servo gateServo;

/* ====== EEPROM Layout ====== */
#define EEPROM_FLAG_ADDR   100
#define EEPROM_BAL_ADDR    0
#define EEPROM_INIT_FLAG   0xAA
// #define EEPROM_INIT_FLAG 0xAB

/* ====== User Structure (FLASH ONLY) ====== */
struct User {
  char name[10];
  char rfid[12];
  char phone[12];
};

const User users[] PROGMEM = {
  {"Mahabub", "D7:85:1D:03", "01XXXXXXXXX"},
  {"Nahid",   "CA:A0:90:02", "01XXXXXXXXX"},
  {"Kawsar",  "16:0D:90:02", "01XXXXXXXXX"}
};

const int initialBalance[] = {1000, 1200, 1500};
const uint8_t USER_COUNT = sizeof(users) / sizeof(users[0]);

/* ====== Buffers ====== */
char cardUID[12];
User tempUser;

/* ====== EEPROM Functions ====== */
int getBalance(uint8_t index) {
  int value;
  EEPROM.get(EEPROM_BAL_ADDR + index * sizeof(int), value);
  return value;
}

void setBalance(uint8_t index, int value) {
  EEPROM.put(EEPROM_BAL_ADDR + index * sizeof(int), value);
}

/* ====== Initialize EEPROM ONCE ====== */
void initEEPROM() {
  if (EEPROM.read(EEPROM_FLAG_ADDR) != EEPROM_INIT_FLAG) {
    for (uint8_t i = 0; i < USER_COUNT; i++) {
      setBalance(i, initialBalance[i]);
    }
    EEPROM.write(EEPROM_FLAG_ADDR, EEPROM_INIT_FLAG);
  }
}

/* ====== Read RFID UID ====== */
void readUID() {
  byte idx = 0;
  for (byte i = 0; i < rfid.uid.size; i++) {
    byte b = rfid.uid.uidByte[i];
    cardUID[idx++] = "0123456789ABCDEF"[b >> 4];
    cardUID[idx++] = "0123456789ABCDEF"[b & 0x0F];
    if (i < rfid.uid.size - 1) cardUID[idx++] = ':';
  }
  cardUID[idx] = '\0';
}

/* ====== Setup ====== */
void setup() {
  Serial.begin(9600);
  pinMode(A1,INPUT);
  pinMode(2, OUTPUT);
  pinMode(3, OUTPUT);
  pinMode(4, OUTPUT);
  SPI.begin();
  rfid.PCD_Init();

  initEEPROM();   // 👈 IMPORTANT

  gateServo.attach(SERVO_PIN);
  gateServo.write(90);

  Wire.begin();
  display.begin(0x3C, true);
  display.clearDisplay();
  display.setTextSize(1);
  display.setTextColor(SH110X_WHITE);

  display.setCursor(0, 0);
  display.println(F("RFID Ready..."));
  display.display();
}

/* ====== Loop ====== */
void loop() {
  
  digitalWrite(2, HIGH);
  digitalWrite(3, LOW);
  digitalWrite(4, LOW);

  int value = analogRead(A1);
  Serial.println(value);
  
    gateServo.write(90);

  if (!rfid.PICC_IsNewCardPresent()) return;
  if (!rfid.PICC_ReadCardSerial()) return;



  readUID();
  rfid.PICC_HaltA();
  rfid.PCD_StopCrypto1();

  bool found = false;

  for (uint8_t i = 0; i < USER_COUNT; i++) {

    memcpy_P(&tempUser, &users[i], sizeof(User));

    if (strcmp(cardUID, tempUser.rfid) == 0) {


      int balance = getBalance(i);

      if (balance >= 100) {
        balance = balance - 100;
        setBalance(i, balance);

        display.clearDisplay();
        display.setCursor(0, 0);
        display.println(F("Payment Successful"));
        display.print(F("Name: "));
        display.println(tempUser.name);
        // display.print(F("Phone: "));
        // display.println(tempUser.phone);
        display.print(F("Charge: "));
        display.println("100");
        display.print(F("New Balance: "));
        display.println(balance);
        display.display();

      digitalWrite(2, LOW);
      digitalWrite(3, LOW);
      digitalWrite(4, HIGH);

      delay(500);

      digitalWrite(2, LOW);
      digitalWrite(3, HIGH);
      digitalWrite(4, LOW);

        gateServo.write(0);
        delay(5000);
        display.clearDisplay();
        display.display();
        gateServo.write(90);
        

      } else {
        display.clearDisplay();
        display.setCursor(0, 0);
        display.println(F("Insufficient Balance"));
        display.display();
      }

      found = true;
      break;
    }
    else if (strcmp(cardUID, "6E:7F:3F:02") == 0) {
    setBalance(0, 500);
    setBalance(1, 1200);
    setBalance(2, 2000);
    }
  }

  if (!found) {
    display.clearDisplay();
    display.setCursor(0, 0);
    display.println(F("Unknown Card"));
    display.println(cardUID);
    display.display();
  }

  memset(&tempUser, 0, sizeof(tempUser));
  delay(1000);
}

