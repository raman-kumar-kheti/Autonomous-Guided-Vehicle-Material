#include <Arduino.h>
#include <SPI.h>
#include <MFRC522.h>

#define PIN_RFID_SS    21
#define PIN_RFID_RST   22

MFRC522 rfid(PIN_RFID_SS, PIN_RFID_RST);

void setup() {
    Serial.begin(115200);
    delay(1000);
    
    Serial.println("\n\n========================================");
    Serial.println("  RFID Isolation Test");
    Serial.println("========================================");

    SPI.begin();
    rfid.PCD_Init();

    byte fw = rfid.PCD_ReadRegister(MFRC522::VersionReg);
    Serial.printf("RFID Firmware Version: 0x%02X\n", fw);

    if (fw == 0x00 || fw == 0xFF) {
        Serial.println("❌ ERROR: RFID is not connected properly.");
        Serial.println("Check MISO, MOSI, SCK, SDA, and 3.3V power.");
    } else {
        Serial.println("✅ SUCCESS: RFID is connected and working!");
        Serial.println("Waiting for a card...");
    }
}

void loop() {
    if (rfid.PICC_IsNewCardPresent() && rfid.PICC_ReadCardSerial()) {
        Serial.print("Card UID: ");
        for (byte i = 0; i < rfid.uid.size; i++) {
            if (i > 0) Serial.print(":");
            if (rfid.uid.uidByte[i] < 0x10) Serial.print("0");
            Serial.print(rfid.uid.uidByte[i], HEX);
        }
        Serial.println();
        rfid.PICC_HaltA();
        delay(1000);
    }
}
