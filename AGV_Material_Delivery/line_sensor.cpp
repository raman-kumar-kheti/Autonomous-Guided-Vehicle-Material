// line_sensor.cpp — moved to sketch root for Arduino CLI compatibility

#include "line_sensor/line_sensor.h"
#include "config/pins.h"
#include "config/constants.h"

LineSensor::LineSensor()
    : leftOnLine(false), centerOnLine(false), rightOnLine(false) {}

void LineSensor::begin() {
    pinMode(PIN_IR_LEFT,   INPUT);
    pinMode(PIN_IR_CENTER, INPUT);
    pinMode(PIN_IR_RIGHT,  INPUT);
}

void LineSensor::readAll() {
    bool rawL = digitalRead(PIN_IR_LEFT);
    bool rawC = digitalRead(PIN_IR_CENTER);
    bool rawR = digitalRead(PIN_IR_RIGHT);

    if (IR_LINE_IS_LOW) {
        leftOnLine   = (rawL == LOW);
        centerOnLine = (rawC == LOW);
        rightOnLine  = (rawR == LOW);
    } else {
        leftOnLine   = (rawL == HIGH);
        centerOnLine = (rawC == HIGH);
        rightOnLine  = (rawR == HIGH);
    }
}

float LineSensor::getError() const {
    float sum   = 0.0f;
    int   count = 0;

    if (leftOnLine)   { sum += -1.0f; count++; }
    if (centerOnLine) { sum +=  0.0f; count++; }
    if (rightOnLine)  { sum += +1.0f; count++; }

    if (count == 0) return 0.0f;
    return sum / (float)count;
}

bool LineSensor::isAtJunction() const {
    return leftOnLine && centerOnLine && rightOnLine;
}

bool LineSensor::isLineLost() const {
    return !leftOnLine && !centerOnLine && !rightOnLine;
}
