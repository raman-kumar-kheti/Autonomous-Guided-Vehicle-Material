// station.cpp — moved to sketch root for Arduino CLI compatibility

#include "station/station.h"
#include "config/constants.h"
#include "utils/logger.h"

StationID Station::fromUID(const String& uid) {
    if (uid == RFID_UID_WAREHOUSE)  return StationID::WAREHOUSE;
    if (uid == RFID_UID_PROD_LINE1) return StationID::PROD_LINE1;
    if (uid == RFID_UID_PROD_LINE2) return StationID::PROD_LINE2;
    if (uid == RFID_UID_CHARGING)   return StationID::CHARGING;

    LOGF("Station: unknown UID → %s", uid.c_str());
    return StationID::NONE;
}

String Station::name(StationID id) {
    switch (id) {
        case StationID::WAREHOUSE:  return "Warehouse (A)";
        case StationID::PROD_LINE1: return "Production Line 1 (B)";
        case StationID::PROD_LINE2: return "Production Line 2 (C)";
        case StationID::CHARGING:   return "Charging Station (D)";
        default:                    return "Unknown";
    }
}

bool Station::isValid(StationID id) {
    return id != StationID::NONE;
}
