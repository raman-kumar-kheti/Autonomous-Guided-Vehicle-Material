// servo_motor.cpp — moved to sketch root for Arduino CLI compatibility
// Named servo_motor.cpp (not servo.cpp) to avoid any conflict with
// the ESP32Servo library internals.

#include "servo/servo.h"
#include "config/pins.h"
#include "config/constants.h"
#include "utils/logger.h"

ServoMotor::ServoMotor() : _angle(-1) {}

void ServoMotor::begin() {
    ESP32PWM::allocateTimer(2);
    ESP32PWM::allocateTimer(3);

    _servo.setPeriodHertz(50);
    _servo.attach(PIN_SERVO, 500, 2400);

    idle();
    LOG("Servo: initialized (SG90, ESP32Servo)");
}

void ServoMotor::load() {
    setAngle(SERVO_LOAD_ANGLE);
    LOG("Servo: LOAD position");
}

void ServoMotor::unload() {
    setAngle(SERVO_UNLOAD_ANGLE);
    LOG("Servo: UNLOAD position");
}

void ServoMotor::idle() {
    setAngle(SERVO_IDLE_ANGLE);
    LOG("Servo: IDLE position");
}

void ServoMotor::setAngle(int degrees) {
    degrees = constrain(degrees, 0, 180);
    _angle  = degrees;
    _servo.write(degrees);
    LOGF("Servo: angle = %d", degrees);
}

int ServoMotor::getAngle() const {
    return _angle;
}
