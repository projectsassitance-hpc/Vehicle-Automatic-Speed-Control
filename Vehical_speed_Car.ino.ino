#include <SPI.h>
#include <MFRC522.h>
#include <Servo.h>

#define SS_PIN 10
#define RST_PIN 9

MFRC522 mfrc522(SS_PIN, RST_PIN);
Servo myServo;

String allowedTags[] = {"d329715", "5dda8a4"}; // Yahan aap apne RFID tags ke UID likhen
int position = 0;
bool is90 = false;

void setup() {
    Serial.begin(9600);
    SPI.begin();
    mfrc522.PCD_Init();
    myServo.attach(6);
    myServo.write(0);
}

void loop() {
    if (!mfrc522.PICC_IsNewCardPresent() || !mfrc522.PICC_ReadCardSerial()) {
        return;
    }

    String tagID = "";
    for (byte i = 0; i < mfrc522.uid.size; i++) {
        tagID += String(mfrc522.uid.uidByte[i], HEX);
    }

    Serial.println("Tag Detected: " + tagID);

    if (tagID.equalsIgnoreCase(allowedTags[0]) || tagID.equalsIgnoreCase(allowedTags[1])) {
        if (!is90) {
            moveServo(90);
            is90 = true;
        } else {
            moveServo(0);
            is90 = false;
        }
    }

    mfrc522.PICC_HaltA();
    mfrc522.PCD_StopCrypto1();
}

void moveServo(int target) {
    int step = (target > position) ? 1 : -1;
    while (position != target) {
        position += step;
        myServo.write(position);
        delay(30);
    }
}