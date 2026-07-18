// motor.cpp — moved to sketch root for Arduino CLI compatibility
// Arduino CLI only compiles .cpp files at the sketch root level.
// Header stays in motor/ subfolder; this file includes it by full path.
//
// NOTE: Uses ESP32 Arduino core v3.x LEDC API.
// ledcAttach(pin, freq, resolution) replaces the old ledcSetup/ledcAttachPin.
// ledcWrite(pin, duty) replaces the old ledcWrite(channel, duty).

#include "motor/motor.h"
#include "config/pins.h"
#include "config/constants.h"
#include "utils/logger.h"

Motor::Motor() {}

void Motor::begin() {
    pinMode(PIN_MOTOR_A_IN1, OUTPUT);
    pinMode(PIN_MOTOR_A_IN2, OUTPUT);
    pinMode(PIN_MOTOR_B_IN3, OUTPUT);
    pinMode(PIN_MOTOR_B_IN4, OUTPUT);

    // ESP32 Arduino core v3.x API — attach PWM directly to pin
    ledcAttach(PIN_MOTOR_A_ENA, MOTOR_PWM_FREQUENCY, MOTOR_PWM_RESOLUTION);
    ledcAttach(PIN_MOTOR_B_ENB, MOTOR_PWM_FREQUENCY, MOTOR_PWM_RESOLUTION);

    stop();
    LOG("Motor: initialized (L298N + LEDC PWM v3.x)");
}

void Motor::forward(int speed) {
    speed = clamp(speed, 0, MOTOR_MAX_SPEED);
    driveLeft(speed);
    driveRight(speed);
}

void Motor::turnLeft(int speed) {
    driveLeft(MOTOR_TURN_SPEED);
    driveRight(clamp(speed, 0, MOTOR_MAX_SPEED));
}

void Motor::turnRight(int speed) {
    driveLeft(clamp(speed, 0, MOTOR_MAX_SPEED));
    driveRight(MOTOR_TURN_SPEED);
}

void Motor::setSpeed(int leftSpeed, int rightSpeed) {
    driveLeft(clamp(leftSpeed,  0, MOTOR_MAX_SPEED));
    driveRight(clamp(rightSpeed, 0, MOTOR_MAX_SPEED));
}

void Motor::stop() {
    digitalWrite(PIN_MOTOR_A_IN1, LOW);
    digitalWrite(PIN_MOTOR_A_IN2, LOW);
    digitalWrite(PIN_MOTOR_B_IN3, LOW);
    digitalWrite(PIN_MOTOR_B_IN4, LOW);
    ledcWrite(PIN_MOTOR_A_ENA, 0);
    ledcWrite(PIN_MOTOR_B_ENB, 0);
}

void Motor::driveLeft(int speed) {
    digitalWrite(PIN_MOTOR_A_IN1, HIGH);
    digitalWrite(PIN_MOTOR_A_IN2, LOW);
    ledcWrite(PIN_MOTOR_A_ENA, (uint8_t)speed);
}

void Motor::driveRight(int speed) {
    digitalWrite(PIN_MOTOR_B_IN3, HIGH);
    digitalWrite(PIN_MOTOR_B_IN4, LOW);
    ledcWrite(PIN_MOTOR_B_ENB, (uint8_t)speed);
}

int Motor::clamp(int v, int lo, int hi) {
    if (v < lo) return lo;
    if (v > hi) return hi;
    return v;
}
