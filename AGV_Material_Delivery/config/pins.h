/**
 * config/pins.h
 * =============
 * All ESP32 GPIO pin assignments for the AGV system.
 * Only change values here — never hardcode pins in module files.
 *
 * Board: ESP32 Dev Board (38-pin)
 */

#ifndef PINS_H
#define PINS_H

// ── Motor Driver: L298N ──────────────────────────────────────
// Motor A = Left Wheel
#define PIN_MOTOR_A_IN1   25
#define PIN_MOTOR_A_IN2   26
#define PIN_MOTOR_A_ENA   32    // PWM speed (LEDC channel A)

// Motor B = Right Wheel
#define PIN_MOTOR_B_IN3   27
#define PIN_MOTOR_B_IN4   14
#define PIN_MOTOR_B_ENB   33    // PWM speed (LEDC channel B)

// ── IR Line Sensors (3-channel module) ───────────────────────
// ESP32 GPIO 34/35/36 are input-only — no pull configuration needed
#define PIN_IR_LEFT     34
#define PIN_IR_CENTER   35
#define PIN_IR_RIGHT    36

// ── Ultrasonic Sensor: HC-SR04 ───────────────────────────────
#define PIN_ULTRASONIC_TRIG   5
#define PIN_ULTRASONIC_ECHO   18

// ── Servo Motor: SG90 ────────────────────────────────────────
#define PIN_SERVO   13      // GPIO 13 avoids SPI MISO conflict

// ── RFID Reader: MFRC522 (Hardware SPI) ──────────────────────
// Hardware SPI pins on ESP32 are fixed:
//   SCK  → GPIO 18  (shared, no conflict)
//   MOSI → GPIO 23
//   MISO → GPIO 19
#define PIN_RFID_SS    21   // Slave Select (CS)
#define PIN_RFID_RST   22   // Reset

#endif // PINS_H
