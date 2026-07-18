/**
 * navigation/navigation.h
 * =======================
 * AGV navigation state machine.
 *
 * Responsibility: Make ALL navigation decisions.
 * Coordinates all hardware modules through a 7-state FSM.
 *
 * ── State Machine ─────────────────────────────────────────────
 *
 *   IDLE
 *     ↓  startMission(job)
 *   MOVE_TO_PICKUP
 *     ↓  RFID matches job.pickup
 *   LOADING          ← stop 3s, servo.load(), servo.idle()
 *     ↓  timer done
 *   MOVE_TO_DESTINATION
 *     ↓  RFID matches job.destination
 *   UNLOADING        ← stop, servo.unload(), servo.idle()
 *     ↓  timer done
 *   RETURN_TO_CHARGING
 *     ↓  RFID matches CHARGING
 *   COMPLETED        ← stop, print "Mission Complete"
 *
 * ── Obstacle Handling (any MOVE_TO_* state) ───────────────────
 *   Obstacle detected → stop motors → wait → resume automatically
 *
 * ── Line Following ────────────────────────────────────────────
 *   Proportional correction:
 *     leftSpeed  = BASE_SPEED + (error * correction_factor)
 *     rightSpeed = BASE_SPEED - (error * correction_factor)
 *   Both clamped to [MOTOR_TURN_SPEED, MOTOR_MAX_SPEED]
 */

#ifndef NAVIGATION_H
#define NAVIGATION_H

#include <Arduino.h>
#include "motor/motor.h"
#include "line_sensor/line_sensor.h"
#include "ultrasonic/ultrasonic.h"
#include "rfid/rfid.h"
#include "servo/servo.h"
#include "station/station.h"

// ── FSM States ────────────────────────────────────────────────
enum class AgvState : uint8_t {
    IDLE                = 0,
    MOVE_TO_PICKUP      = 1,
    LOADING             = 2,
    MOVE_TO_DESTINATION = 3,
    UNLOADING           = 4,
    RETURN_TO_CHARGING  = 5,
    COMPLETED           = 6
};

class Navigation {
public:
    Navigation(Motor&       motor,
               LineSensor&  lineSensor,
               Ultrasonic&  ultrasonic,
               RFID&        rfid,
               ServoMotor&  servo);

    /** Initialize and set state to IDLE. Call once in setup(). */
    void begin();

    /**
     * Main update — call every loop().
     * Drives the state machine, line following, and obstacle detection.
     */
    void update();

    /**
     * Assign a job and begin the mission.
     * AGV must be in IDLE state and positioned at Charging Station.
     */
    void startMission(const DeliveryJob& job);

    /** Returns the current FSM state. */
    AgvState getState() const;

    /** Returns human-readable state name for debug output. */
    static String stateName(AgvState s);

private:
    // Hardware references
    Motor&      _motor;
    LineSensor& _lineSensor;
    Ultrasonic& _ultrasonic;
    RFID&       _rfid;
    ServoMotor& _servo;

    // State machine
    AgvState    _state;
    DeliveryJob _job;
    bool        _obstacleWasDetected;  // Track for resume logging

    // Timing
    unsigned long _stateEnteredMs;
    unsigned long _lastUltrasonicMs;

    // ── State handlers ──────────────────────────────────────
    void handleIdle();
    void handleMoveToPickup();
    void handleLoading();
    void handleMoveToDestination();
    void handleUnloading();
    void handleReturnToCharging();
    void handleCompleted();

    // ── Shared helpers ──────────────────────────────────────

    /**
     * Proportional line following step.
     * Reads LineSensor error and adjusts motor speeds.
     * Returns true if obstacle was detected (motors stopped).
     */
    bool followLineStep();

    /**
     * Check RFID: if a card is present, read its UID and return StationID.
     * Returns StationID::NONE if no card or unknown card.
     */
    StationID scanStation();

    /** Throttled ultrasonic check (max once per ULTRASONIC_POLL_MS). */
    bool checkObstacle();

    /** Transition to a new state and reset timing. */
    void transitionTo(AgvState newState);

    /** Returns milliseconds spent in the current state. */
    unsigned long elapsedMs() const;
};

#endif // NAVIGATION_H
