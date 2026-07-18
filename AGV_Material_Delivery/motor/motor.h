/**
 * motor/motor.h
 * =============
 * Controls two DC motors via L298N H-bridge.
 *
 * Motor A = Left wheel  (IN1, IN2, ENA)
 * Motor B = Right wheel (IN3, IN4, ENB)
 *
 * Movement rules (per AGV spec):
 *   Straight   → both motors same speed
 *   Turn Left  → slow left motor, keep right motor
 *   Turn Right → slow right motor, keep left motor
 *   Stop       → stop both motors
 *
 * NO reverse movement. NO U-turns. NO pivot spins.
 */

#ifndef MOTOR_H
#define MOTOR_H

#include <Arduino.h>

class Motor {
public:
    Motor();

    /** Initialize GPIO and LEDC PWM. Call once in setup(). */
    void begin();

    /**
     * Drive both motors forward at the same speed.
     * @param speed 0–255
     */
    void forward(int speed);

    /**
     * Turn left: slow the left motor, keep right at full speed.
     * @param speed Full speed of the right (outer) wheel (0–255)
     */
    void turnLeft(int speed);

    /**
     * Turn right: slow the right motor, keep left at full speed.
     * @param speed Full speed of the left (outer) wheel (0–255)
     */
    void turnRight(int speed);

    /**
     * Set individual wheel speeds for proportional line correction.
     * Both values are clamped to [0, 255]. No reverse.
     */
    void setSpeed(int leftSpeed, int rightSpeed);

    /** Stop both motors. */
    void stop();

private:
    void  driveLeft(int speed);    // 0–255, forward only
    void  driveRight(int speed);   // 0–255, forward only
    int   clamp(int v, int lo, int hi);
};

#endif // MOTOR_H
