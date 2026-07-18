/**
 * config/constants.h
 * ==================
 * All tunable constants, thresholds, and RFID station UIDs.
 *
 * HOW TO FIND YOUR RFID UIDs:
 *   1. Set AGV_DEBUG 1 below
 *   2. Upload firmware, open Serial Monitor at 115200 baud
 *   3. Tap each card — its UID prints as "XX:XX:XX:XX"
 *   4. Copy each UID into the correct define below
 */

#ifndef CONSTANTS_H
#define CONSTANTS_H

// ── Debug ─────────────────────────────────────────────────────
#define AGV_DEBUG  1    // 1 = Serial output ON | 0 = OFF (production)

// ── Motor PWM (ESP32 LEDC) ────────────────────────────────────
#define MOTOR_PWM_CHANNEL_A   0
#define MOTOR_PWM_CHANNEL_B   1
#define MOTOR_PWM_FREQUENCY   1000   // Hz
#define MOTOR_PWM_RESOLUTION  8      // bits → range 0–255

// ── Motor Speeds (0–255) ──────────────────────────────────────
#define MOTOR_BASE_SPEED   160   // Straight-line cruise speed
#define MOTOR_TURN_SPEED    80   // Speed of the SLOWED wheel during turns
#define MOTOR_MAX_SPEED    220   // Hard cap to protect motors

// ── IR Line Sensor ────────────────────────────────────────────
// true  → sensor outputs LOW  when black line is detected (most common)
// false → sensor outputs HIGH when black line is detected
#define IR_LINE_IS_LOW  true

// ── Ultrasonic Obstacle Detection ────────────────────────────
#define ULTRASONIC_OBSTACLE_CM   20.0f   // Stop if closer than this
#define ULTRASONIC_TIMEOUT_US    30000UL // Max echo wait (µs)
#define ULTRASONIC_POLL_MS       80UL    // How often to ping (ms)

// ── Servo Angles ─────────────────────────────────────────────
#define SERVO_IDLE_ANGLE     90    // Neutral / travel position
#define SERVO_LOAD_ANGLE     10    // Arm down — simulates picking up
#define SERVO_UNLOAD_ANGLE   10    // Arm down — simulates placing down

// ── Station Timing ───────────────────────────────────────────
#define STATION_STOP_MS    3000   // Pause at station before servo (ms)
#define SERVO_ACTION_MS    1500   // Time for servo travel to complete (ms)

// ── RFID Station UIDs ─────────────────────────────────────────
// Replace placeholders with your actual card UIDs (UPPERCASE)
#define RFID_UID_WAREHOUSE    "AA:BB:CC:DD"   // Station A — Warehouse
#define RFID_UID_PROD_LINE1   "11:22:33:44"   // Station B — Production Line 1
#define RFID_UID_PROD_LINE2   "55:66:77:88"   // Station C — Production Line 2
#define RFID_UID_CHARGING     "99:AA:BB:CC"   // Station D — Charging Station

#endif // CONSTANTS_H
