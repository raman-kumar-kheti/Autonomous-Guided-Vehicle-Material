/**
 * ultrasonic/ultrasonic.h
 * =======================
 * HC-SR04 ultrasonic sensor driver.
 *
 * Responsibility: Detect obstacles ONLY.
 * This module does NOT make navigation decisions.
 *
 * Measurement range: ~2 cm to ~400 cm.
 * Uses a timeout to avoid blocking the main loop.
 */

#ifndef ULTRASONIC_H
#define ULTRASONIC_H

#include <Arduino.h>

class Ultrasonic {
public:
    Ultrasonic();

    /** Configure TRIG/ECHO pins. Call once in setup(). */
    void begin();

    /**
     * Trigger one distance measurement.
     * @return Distance in cm, or -1.0 if out of range / timeout.
     *
     * Avoid calling more often than every 60 ms to prevent
     * echo interference from previous measurement.
     */
    float getDistanceCm();

    /**
     * Returns true if an obstacle is detected within
     * ULTRASONIC_OBSTACLE_CM (configured in config/constants.h).
     */
    bool isObstacleDetected();
};

#endif // ULTRASONIC_H
