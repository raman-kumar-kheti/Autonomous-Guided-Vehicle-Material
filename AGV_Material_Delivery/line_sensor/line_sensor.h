/**
 * line_sensor/line_sensor.h
 * =========================
 * 3-channel IR line sensor reader.
 *
 * Responsibility: Detect and follow the black line ONLY.
 * This module does NOT make navigation decisions.
 *
 * Sensor layout (front-facing view of robot):
 *
 *    [LEFT]  [CENTER]  [RIGHT]
 *         ←  Robot →
 *
 * getError() returns a signed correction value:
 *   -1.0 = line is hard left  (turn left)
 *    0.0 = line is centered   (go straight)
 *   +1.0 = line is hard right (turn right)
 *
 * The Navigation module uses this value to adjust motor speeds.
 */

#ifndef LINE_SENSOR_H
#define LINE_SENSOR_H

#include <Arduino.h>

class LineSensor {
public:
    LineSensor();

    /** Configure input pins. Call once in setup(). */
    void begin();

    /**
     * Read all three sensors. Call ONCE at the start of every loop().
     * Updates leftOnLine, centerOnLine, rightOnLine.
     */
    void readAll();

    /**
     * Returns line position error for proportional motor correction.
     * Range: -1.0 (far left) to +1.0 (far right). 0.0 = centered.
     */
    float getError() const;

    /** Returns true when ALL 3 sensors detect black (wide station marker). */
    bool isAtJunction() const;

    /** Returns true when NO sensor detects black (line lost). */
    bool isLineLost() const;

    // Individual sensor states — true means "on the black line"
    bool leftOnLine;
    bool centerOnLine;
    bool rightOnLine;
};

#endif // LINE_SENSOR_H
