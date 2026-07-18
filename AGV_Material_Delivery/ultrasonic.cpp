// ultrasonic.cpp — moved to sketch root for Arduino CLI compatibility

#include "ultrasonic/ultrasonic.h"
#include "config/pins.h"
#include "config/constants.h"
#include "utils/logger.h"

Ultrasonic::Ultrasonic() {}

void Ultrasonic::begin() {
    pinMode(PIN_ULTRASONIC_TRIG, OUTPUT);
    pinMode(PIN_ULTRASONIC_ECHO, INPUT);
    digitalWrite(PIN_ULTRASONIC_TRIG, LOW);
    LOG("Ultrasonic: initialized (HC-SR04)");
}

float Ultrasonic::getDistanceCm() {
    digitalWrite(PIN_ULTRASONIC_TRIG, LOW);
    delayMicroseconds(2);
    digitalWrite(PIN_ULTRASONIC_TRIG, HIGH);
    delayMicroseconds(10);
    digitalWrite(PIN_ULTRASONIC_TRIG, LOW);

    unsigned long duration = pulseIn(PIN_ULTRASONIC_ECHO, HIGH, ULTRASONIC_TIMEOUT_US);
    if (duration == 0) return -1.0f;
    return (float)duration / 58.0f;
}

bool Ultrasonic::isObstacleDetected() {
    float dist = getDistanceCm();
    if (dist < 0.0f) return false;
    return dist <= ULTRASONIC_OBSTACLE_CM;
}
