// navigation.cpp — moved to sketch root for Arduino CLI compatibility

#include "navigation/navigation.h"
#include "config/constants.h"
#include "utils/logger.h"

static const float CORRECTION_FACTOR = 80.0f;

Navigation::Navigation(Motor&      motor,
                       LineSensor& lineSensor,
                       Ultrasonic& ultrasonic,
                       RFID&       rfid,
                       ServoMotor& servo)
    : _motor(motor),
      _lineSensor(lineSensor),
      _ultrasonic(ultrasonic),
      _rfid(rfid),
      _servo(servo),
      _state(AgvState::IDLE),
      _job({ StationID::NONE, StationID::NONE }),
      _obstacleWasDetected(false),
      _stateEnteredMs(0),
      _lastUltrasonicMs(0) {
}

void Navigation::begin() {
    transitionTo(AgvState::IDLE);
    LOG("Navigation: ready — AGV at Charging Station");
}

void Navigation::startMission(const DeliveryJob& job) {
    if (_state != AgvState::IDLE) {
        LOG("Navigation: startMission() ignored — not in IDLE");
        return;
    }
    _job = job;
    LOGF("Mission: Pickup=%s | Destination=%s",
         Station::name(job.pickup).c_str(),
         Station::name(job.destination).c_str());
    transitionTo(AgvState::MOVE_TO_PICKUP);
}

AgvState Navigation::getState() const { return _state; }

String Navigation::stateName(AgvState s) {
    switch (s) {
        case AgvState::IDLE:                return "IDLE";
        case AgvState::MOVE_TO_PICKUP:      return "MOVE_TO_PICKUP";
        case AgvState::LOADING:             return "LOADING";
        case AgvState::MOVE_TO_DESTINATION: return "MOVE_TO_DESTINATION";
        case AgvState::UNLOADING:           return "UNLOADING";
        case AgvState::RETURN_TO_CHARGING:  return "RETURN_TO_CHARGING";
        case AgvState::COMPLETED:           return "COMPLETED";
        default:                            return "UNKNOWN";
    }
}

void Navigation::update() {
    _lineSensor.readAll();

    switch (_state) {
        case AgvState::IDLE:                handleIdle();               break;
        case AgvState::MOVE_TO_PICKUP:      handleMoveToPickup();       break;
        case AgvState::LOADING:             handleLoading();            break;
        case AgvState::MOVE_TO_DESTINATION: handleMoveToDestination();  break;
        case AgvState::UNLOADING:           handleUnloading();          break;
        case AgvState::RETURN_TO_CHARGING:  handleReturnToCharging();   break;
        case AgvState::COMPLETED:           handleCompleted();          break;
    }
}

void Navigation::handleIdle() {
    _motor.stop();
}

void Navigation::handleMoveToPickup() {
    StationID detected = scanStation();
    if (detected == _job.pickup) {
        _motor.stop();
        LOGF("Arrived at pickup: %s", Station::name(detected).c_str());
        transitionTo(AgvState::LOADING);
        return;
    }
    followLineStep();
}

void Navigation::handleLoading() {
    unsigned long elapsed = elapsedMs();
    _motor.stop();

    if (elapsed < STATION_STOP_MS) return;  // Waiting phase

    if (elapsed < STATION_STOP_MS + SERVO_ACTION_MS) {
        if (elapsed < STATION_STOP_MS + 50) _servo.load();
        return;
    }

    _servo.idle();
    LOG("Loading complete");
    transitionTo(AgvState::MOVE_TO_DESTINATION);
}

void Navigation::handleMoveToDestination() {
    StationID detected = scanStation();
    if (detected == _job.destination) {
        _motor.stop();
        LOGF("Arrived at destination: %s", Station::name(detected).c_str());
        transitionTo(AgvState::UNLOADING);
        return;
    }
    followLineStep();
}

void Navigation::handleUnloading() {
    unsigned long elapsed = elapsedMs();
    _motor.stop();

    if (elapsed < STATION_STOP_MS) return;

    if (elapsed < STATION_STOP_MS + SERVO_ACTION_MS) {
        if (elapsed < STATION_STOP_MS + 50) _servo.unload();
        return;
    }

    _servo.idle();
    LOG("Unloading complete");
    transitionTo(AgvState::RETURN_TO_CHARGING);
}

void Navigation::handleReturnToCharging() {
    StationID detected = scanStation();
    if (detected == StationID::CHARGING) {
        _motor.stop();
        transitionTo(AgvState::COMPLETED);
        return;
    }
    followLineStep();
}

void Navigation::handleCompleted() {
    _motor.stop();
    if (elapsedMs() < 100) {
        Serial.println("========================================");
        Serial.println("         MISSION COMPLETE!");
        Serial.print  ("  Pickup:      "); Serial.println(Station::name(_job.pickup));
        Serial.print  ("  Destination: "); Serial.println(Station::name(_job.destination));
        Serial.println("  AGV returned to Charging Station (D)");
        Serial.println("========================================");
    }
}

bool Navigation::followLineStep() {
    if (checkObstacle()) {
        _motor.stop();
        if (!_obstacleWasDetected) {
            LOG("Obstacle detected — stopped");
            _obstacleWasDetected = true;
        }
        return true;
    }
    if (_obstacleWasDetected) {
        LOG("Obstacle cleared — resuming");
        _obstacleWasDetected = false;
    }

    float error      = _lineSensor.getError();
    float correction = error * CORRECTION_FACTOR;

    int leftSpeed  = constrain((int)(MOTOR_BASE_SPEED + correction), MOTOR_TURN_SPEED, MOTOR_MAX_SPEED);
    int rightSpeed = constrain((int)(MOTOR_BASE_SPEED - correction), MOTOR_TURN_SPEED, MOTOR_MAX_SPEED);

    _motor.setSpeed(leftSpeed, rightSpeed);
    return false;
}

StationID Navigation::scanStation() {
    if (!_rfid.isCardPresent()) return StationID::NONE;
    String uid    = _rfid.readUID();
    StationID id  = Station::fromUID(uid);
    if (id != StationID::NONE)
        LOGF("Station detected: %s", Station::name(id).c_str());
    return id;
}

bool Navigation::checkObstacle() {
    unsigned long now = millis();
    if ((now - _lastUltrasonicMs) < ULTRASONIC_POLL_MS) return false;
    _lastUltrasonicMs = now;
    return _ultrasonic.isObstacleDetected();
}

void Navigation::transitionTo(AgvState newState) {
    _stateEnteredMs      = millis();
    _obstacleWasDetected = false;
    _state               = newState;
    LOG_STATE(stateName(newState));
}

unsigned long Navigation::elapsedMs() const {
    return millis() - _stateEnteredMs;
}
