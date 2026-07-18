/**
 * servo/servo.h
 * =============
 * SG90 servo controller for material loading and unloading.
 *
 * Responsibility: Simulate loading and unloading ONLY.
 *
 * Library required: "ESP32Servo" by Kevin Harrington
 * Install via Arduino Library Manager.
 * (Standard Arduino Servo library does NOT work on ESP32.)
 *
 * Angle positions (configured in config/constants.h):
 *   SERVO_IDLE_ANGLE   → neutral / travel position (90°)
 *   SERVO_LOAD_ANGLE   → arm down, material gripped  (10°)
 *   SERVO_UNLOAD_ANGLE → arm down, material released  (10°)
 */

#ifndef SERVO_H
#define SERVO_H

#include <Arduino.h>
#include <ESP32Servo.h>

class ServoMotor {
public:
    ServoMotor();

    /** Attach servo and move to idle position. Call once in setup(). */
    void begin();

    /**
     * Move to SERVO_LOAD_ANGLE.
     * Call when AGV arrives at the pickup station.
     */
    void load();

    /**
     * Move to SERVO_UNLOAD_ANGLE.
     * Call when AGV arrives at the destination station.
     */
    void unload();

    /**
     * Move to SERVO_IDLE_ANGLE (neutral / travel position).
     * Call after loading/unloading is complete.
     */
    void idle();

    /** Move to a specific angle (0–180°). */
    void setAngle(int degrees);

    /** Returns last commanded angle in degrees. */
    int getAngle() const;

private:
    Servo _servo;
    int   _angle;
};

#endif // SERVO_H
