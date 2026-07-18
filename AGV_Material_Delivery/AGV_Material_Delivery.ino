/**
 * AGV_Material_Delivery.ino
 * =========================
 * Autonomous Guided Vehicle — Material Delivery System
 * Industrial Exhibition Project
 *
 * Board    : ESP32 Dev Board
 * Framework: Arduino
 *
 * ──────────────────────────────────────────────────────────────
 * FACTORY LAYOUT (Clockwise Loop — No Dead Ends, No U-Turns)
 * ──────────────────────────────────────────────────────────────
 *
 *          [A — Warehouse]
 *                 │
 *  [D—Charging]───┤───[B—Production Line 1]
 *                 │
 *          [C — Production Line 2]
 *
 * ──────────────────────────────────────────────────────────────
 * EXAMPLE MISSION (defined in setup())
 * ──────────────────────────────────────────────────────────────
 *   Start    : Charging Station (D)
 *   Pickup   : Warehouse (A)
 *   Deliver  : Production Line 2 (C)
 *   Return   : Charging Station (D)
 *
 * ──────────────────────────────────────────────────────────────
 * FIRST-TIME SETUP
 * ──────────────────────────────────────────────────────────────
 *  1. Install libraries (Arduino Library Manager):
 *       - "MFRC522" by GithubCommunity
 *       - "ESP32Servo" by Kevin Harrington
 *
 *  2. Discover RFID UIDs:
 *       Set AGV_DEBUG 1 in config/constants.h
 *       Upload → open Serial Monitor at 115200 baud
 *       Scan each card → copy UID into config/constants.h
 *
 *  3. Verify motor direction:
 *       If a wheel runs backwards, swap its IN1/IN2 wires
 *       OR swap the pin defines in config/pins.h
 *
 *  4. Tune line following:
 *       Adjust CORRECTION_FACTOR in navigation/navigation.cpp
 *       Start with 60–80. Increase if correction is sluggish.
 *
 *  5. Set AGV_DEBUG 0 for production.
 */

#include <Arduino.h>

// ── Module includes ───────────────────────────────────────────
#include "motor/motor.h"
#include "line_sensor/line_sensor.h"
#include "ultrasonic/ultrasonic.h"
#include "rfid/rfid.h"
#include "servo/servo.h"
#include "station/station.h"
#include "navigation/navigation.h"

// ── Hardware module instances ─────────────────────────────────
Motor      motor;
LineSensor lineSensor;
Ultrasonic ultrasonic;
RFID       rfid;
ServoMotor servoMotor;

// ── Navigation controller ─────────────────────────────────────
Navigation navigation(motor, lineSensor, ultrasonic, rfid, servoMotor);

// ── setup() — initialize hardware only ───────────────────────
void setup() {
    Serial.begin(115200);
    delay(500);

    Serial.println("========================================");
    Serial.println("  AGV Material Delivery System");
    Serial.println("  Industrial Exhibition v1.0");
    Serial.println("  Board: ESP32 | Framework: Arduino");
    Serial.println("========================================");

    // Initialize hardware modules
    motor.begin();
    lineSensor.begin();
    ultrasonic.begin();
    rfid.begin();
    servoMotor.begin();

    // Initialize navigation (must be last)
    navigation.begin();

    // ── Define delivery mission ───────────────────────────────
    // Modify pickup and destination to change the delivery task.
    //
    // Available stations:
    //   StationID::WAREHOUSE    — Station A (pickup origin)
    //   StationID::PROD_LINE1   — Station B (delivery destination)
    //   StationID::PROD_LINE2   — Station C (delivery destination)
    //   StationID::CHARGING     — Station D (home base — do NOT use as destination)
    //
    DeliveryJob mission = {
        .pickup      = StationID::WAREHOUSE,   // Pick up from Warehouse (A)
        .destination = StationID::PROD_LINE2   // Deliver to Production Line 2 (C)
    };

    navigation.startMission(mission);

    Serial.println("Mission assigned — AGV starting.");
    Serial.println("========================================");
}

// ── loop() — keep small and clean ────────────────────────────
void loop() {
    // All logic is inside Navigation::update().
    // This keeps loop() minimal and readable.
    navigation.update();

    // Small delay to keep ESP32 watchdog happy.
    // Does not affect line following (timing is measured with millis()).
    delay(5);
}
