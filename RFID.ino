#include <LiquidCrystal_I2C.h>
#include <SPI.h>
#include <MFRC522.h>

#define RST_PIN 9
#define SS_PIN 10

uint8_t shubhamUID[] = {0xD9, 0xEF, 0x3D, 0x55};
uint8_t mahirieUID[] = {0x89, 0x95, 0x40, 0x55};
uint8_t aryamanUID[] = {0x99, 0x7E, 0x3F, 0x55};

bool shubhamEntered = false;
bool mahirieEntered = false;
bool aryamanEntered = false;

byte readCard[4];

LiquidCrystal_I2C lcd(0x27, 16, 2);
MFRC522 mfrc522(SS_PIN, RST_PIN);

void setup() {
  Serial.begin(9600);
  lcd.init();
  lcd.backlight();
  SPI.begin();
  mfrc522.PCD_Init();
  delay(1000);
  mfrc522.PCD_DumpVersionToSerial();

  lcd.setCursor(2, 0);
  lcd.print("Put your card");
  Serial.println("System Ready - Waiting for Card...");
}

void loop() {
  if (!mfrc522.PICC_IsNewCardPresent() || !mfrc522.PICC_ReadCardSerial()) {
    return;
  }

  for (uint8_t i = 0; i < 4; i++) {
    readCard[i] = mfrc522.uid.uidByte[i];
  }

  Serial.print("Scanned UID: ");
  for (uint8_t i = 0; i < 4; i++) {
    Serial.print(readCard[i], HEX);
    Serial.print(" ");
  }
  Serial.println();

  lcd.clear();
  lcd.setCursor(0, 0);
  lcd.print("MPSTME");

  if (memcmp(readCard, shubhamUID, 4) == 0) {
    toggleUser("Shubham", shubhamEntered);
  } 
  else if (memcmp(readCard, mahirieUID, 4) == 0) {
    toggleUser("Mahirie", mahirieEntered);
  } 
  else if (memcmp(readCard, aryamanUID, 4) == 0) {
    toggleUser("Aryaman", aryamanEntered);
  } 
  else {
    lcd.setCursor(0, 1);
    lcd.print("Access Denied");
    Serial.println("Access Denied");
  }

  delay(1500);
  lcd.clear();
  lcd.setCursor(2, 0);
  lcd.print("Put your card");

  mfrc522.PICC_HaltA();
  mfrc522.PCD_StopCrypto1();
}

void toggleUser(const char* name, bool &entered) {
  lcd.setCursor(0, 1);
  if (entered) {
    lcd.print(name);
    lcd.print(" Left   ");
    Serial.print(name);
    Serial.println(" Left");
    entered = false;
  } else {
    lcd.print(name);
    lcd.print(" Entered");
    Serial.print(name);
    Serial.println(" Entered");
    entered = true;
  }
}