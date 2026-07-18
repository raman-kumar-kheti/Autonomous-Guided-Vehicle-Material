// rfid.cpp — moved to sketch root for Arduino CLI compatibility

#include "rfid/rfid.h"
#include "config/pins.h"
#include "utils/logger.h"
#include <SPI.h>

RFID::RFID() : _mfrc(PIN_RFID_SS, PIN_RFID_RST) {}

void RFID::begin() {
    SPI.begin();
    _mfrc.PCD_Init();

    byte fw = _mfrc.PCD_ReadRegister(MFRC522::VersionReg);
    LOGF("RFID: initialized | Firmware: 0x%02X", fw);

    if (fw == 0x00 || fw == 0xFF) {
        LOG("RFID: WARNING — bad firmware read. Check SPI wiring.");
    }
}

bool RFID::isCardPresent() {
    if (!_mfrc.PICC_IsNewCardPresent()) return false;
    if (!_mfrc.PICC_ReadCardSerial())   return false;
    return true;
}

String RFID::readUID() {
    String uid = "";
    for (byte i = 0; i < _mfrc.uid.size; i++) {
        if (i > 0) uid += ":";
        if (_mfrc.uid.uidByte[i] < 0x10) uid += "0";
        uid += String(_mfrc.uid.uidByte[i], HEX);
    }
    uid.toUpperCase();

    _mfrc.PICC_HaltA();
    _mfrc.PCD_StopCrypto1();

    LOGF("RFID: scanned → %s", uid.c_str());
    return uid;
}
