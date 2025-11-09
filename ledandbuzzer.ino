#include <SPI.h>
#include <MFRC522.h>

#define SS_PIN 5 
#define RST_PIN 4 
#define LED_PIN 2 
#define BUZZER_PIN 15

MFRC522 mfrc522(SS_PIN, RST_PIN);
byte validUID[4] = {0xDE, 0xAD, 0xBE, 0xEF};

void setup() { 
  Serial.begin(115200); 
  SPI.begin(); 
  mfrc522.PCD_Init(); 
  pinMode(LED_PIN, OUTPUT); 
  pinMode(BUZZER_PIN, OUTPUT); 
}

void loop() { 
  if (!mfrc522.PICC_IsNewCardPresent() || !mfrc522.PICC_ReadCardSerial()) 
    return;

  if (isUIDMatch(mfrc522.uid.uidByte, validUID)) {
    blinkAndBeep(LED_PIN, BUZZER_PIN, 1, 200); 
    Serial.println("Valid User"); 
  } else { 
    blinkAndBeep(LED_PIN, BUZZER_PIN, 3, 200); 
    Serial.println("Unknown User"); 
  }

  mfrc522.PICC_HaltA(); 
}

bool isUIDMatch(byte *a, byte *b) { 
  for (byte i = 0; i < 4; i++) { 
    if (a[i] != b[i]) return false; 
  } 
  return true; 
}

void blinkAndBeep(int ledPin, int buzzerPin, int times, int delayTime) {
  for (int i = 0; i < times; i++) {
    digitalWrite(ledPin, HIGH); 
    digitalWrite(buzzerPin, HIGH); 
    delay(delayTime); 
    digitalWrite(ledPin, LOW); 
    digitalWrite(buzzerPin, LOW); 
    delay(delayTime); 
  } 
}