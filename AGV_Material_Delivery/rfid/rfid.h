/**
 * rfid/rfid.h
 * ===========
 * MFRC522 RFID reader wrapper.
 *
 * Responsibility: Detect the current station ONLY.
 * This module reads UIDs and returns them as strings.
 * Station identification is handled by the Station module.
 *
 * Library required: "MFRC522" by GithubCommunity
 * Install via Arduino Library Manager.
 *
 * SPI pins (fixed on ESP32):
 *   SCK  → GPIO 18
 *   MOSI → GPIO 23
 *   MISO → GPIO 19
 *   SS   → PIN_RFID_SS  (config/pins.h)
 *   RST  → PIN_RFID_RST (config/pins.h)
 */

#ifndef RFID_H
#define RFID_H

#include <Arduino.h>
#include <MFRC522.h>

class RFID {
public:
    RFID();

    /** Initialize SPI and MFRC522. Call once in setup(). */
    void begin();

    /**
     * Returns true if a new card is present and readable.
     * Non-blocking — safe to call every loop().
     */
    bool isCardPresent();

    /**
     * Reads the UID of the current card as an uppercase hex string.
     * Format: "A1:B2:C3:D4"
     *
     * Also halts the card so it can be re-read on the next pass.
     * Only call after isCardPresent() returns true.
     */
    String readUID();

private:
    MFRC522 _mfrc;  // Hardware driver instance
};

#endif // RFID_H
