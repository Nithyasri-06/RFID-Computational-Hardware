#include <Wire.h>
#include <LiquidCrystal_I2C.h>
#include <SPI.h>
#include <MFRC522.h>
#include <ESP32Servo.h>
#include <ThreeWire.h>
#include <RtcDS1302.h>

#define SS_PIN 5
#define RST_PIN 4
#define LED_PIN 2
#define BUZZER_PIN 15
#define SERVO_PIN 13
#define DS1302_CLK 14
#define DS1302_IO  19
#define DS1302_CE  5

byte knownUID[] = { 0xED, 0x0D, 0x0C, 0x32 };
LiquidCrystal_I2C lcd(0x27, 16, 2);
MFRC522 mfrc522(SS_PIN, RST_PIN);
Servo gateServo;
ThreeWire myWire(DS1302_IO, DS1302_CLK, DS1302_CE);
RtcDS1302<ThreeWire> Rtc(myWire);

void setup() {
  Serial.begin(115200);
  SPI.begin();
  mfrc522.PCD_Init();
  pinMode(LED_PIN, OUTPUT);
  pinMode(BUZZER_PIN, OUTPUT);
  lcd.begin(); lcd.backlight();
  lcd.setCursor(0, 0);
  lcd.print("Scan your card");

  gateServo.setPeriodHertz(50);
  gateServo.attach(SERVO_PIN, 500, 2400);
  gateServo.write(0);

  Rtc.Begin();
  RtcDateTime customTime(2025, 4, 19, 15, 45, 00);
  Rtc.SetDateTime(customTime);
  if (!Rtc.IsDateTimeValid()) Serial.println("RTC not valid!");
  if (!Rtc.GetIsRunning()) Rtc.SetIsRunning(true);
  printDateTime(Rtc.GetDateTime());
}

void loop() {
  if (!mfrc522.PICC_IsNewCardPresent() || !mfrc522.PICC_ReadCardSerial()) return;

  bool match = true;
  lcd.clear(); lcd.setCursor(0, 0); lcd.print("UID: ");
  for (byte i = 0; i < mfrc522.uid.size; i++) {
    lcd.print(mfrc522.uid.uidByte[i], HEX);
    if (i < mfrc522.uid.size - 1) lcd.print(":");
    if (mfrc522.uid.uidByte[i] != knownUID[i]) match = false;
  }

  lcd.setCursor(0, 1);
  if (match) {
    Serial.println("✅ Access Granted");
    lcd.print("Access: Granted");
    digitalWrite(LED_PIN, HIGH); digitalWrite(BUZZER_PIN, HIGH);
    gateServo.write(180); delay(500);
    digitalWrite(LED_PIN, LOW); digitalWrite(BUZZER_PIN, LOW);
    delay(3000); gateServo.write(0);
  } else {
    Serial.println("❌ Access Denied");
    lcd.print("Access: Denied");
    for (int i = 0; i < 3; i++) {
      digitalWrite(LED_PIN, HIGH); digitalWrite(BUZZER_PIN, HIGH);
      delay(200); digitalWrite(LED_PIN, LOW); digitalWrite(BUZZER_PIN, LOW);
      delay(200);
    }
    gateServo.write(0);
  }

  printDateTime(Rtc.GetDateTime());
  mfrc522.PICC_HaltA(); mfrc522.PCD_StopCrypto1();
  delay(1000);
}

void printDateTime(const RtcDateTime& dt) {
  char datestring[20];
  snprintf_P(datestring, sizeof(datestring), PSTR("%02u/%02u/%04u %02u:%02u:%02u"),
             dt.Month(), dt.Day(), dt.Year(),
             dt.Hour(), dt.Minute(), dt.Second());
  Serial.println(datestring);
}