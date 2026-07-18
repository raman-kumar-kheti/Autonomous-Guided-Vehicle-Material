/**
 * station/station.h
 * =================
 * Factory station definitions and delivery job structure.
 *
 * Factory Layout (Clockwise Loop):
 *
 *         [A — Warehouse]
 *               │
 *   [D—Charging]────────[B—Prod Line 1]
 *               │
 *         [C — Prod Line 2]
 *
 * The robot always travels clockwise.
 * Each station has exactly one RFID tag.
 * UIDs are configured in config/constants.h.
 */

#ifndef STATION_H
#define STATION_H

#include <Arduino.h>

// ── Station Identifiers ───────────────────────────────────────
enum class StationID : uint8_t {
    NONE        = 0,
    WAREHOUSE   = 1,   // Station A — material pickup origin
    PROD_LINE1  = 2,   // Station B — production destination
    PROD_LINE2  = 3,   // Station C — production destination
    CHARGING    = 4    // Station D — home base, mission start/end
};

// ── Delivery Job ──────────────────────────────────────────────
// Defines a complete AGV delivery mission.
struct DeliveryJob {
    StationID pickup;       // Station where material is loaded (e.g. WAREHOUSE)
    StationID destination;  // Station where material is delivered (e.g. PROD_LINE2)
};

// ── Station Utility Class ─────────────────────────────────────
class Station {
public:
    /**
     * Convert a scanned RFID UID string to a StationID.
     * UIDs are configured in config/constants.h.
     * Returns StationID::NONE if UID is not recognized.
     */
    static StationID fromUID(const String& uid);

    /**
     * Returns a human-readable name for a station.
     * Example: Station::name(StationID::WAREHOUSE) → "Warehouse (A)"
     */
    static String name(StationID id);

    /**
     * Returns true if the station is a valid, known station.
     */
    static bool isValid(StationID id);
};

#endif // STATION_H
