/**
 * utils/logger.h
 * ==============
 * Serial debug logging macros.
 *
 * Controlled by AGV_DEBUG in config/constants.h:
 *   AGV_DEBUG 1 → LOG/LOGF/LOG_STATE print to Serial
 *   AGV_DEBUG 0 → All macros become empty (zero overhead)
 *
 * Usage:
 *   LOG("Motor initialized");
 *   LOGF("Speed: %d", speed);
 *   LOG_STATE("NAVIGATING");
 */

#ifndef LOGGER_H
#define LOGGER_H

#include <Arduino.h>
#include "config/constants.h"

#if AGV_DEBUG

  #define LOG(msg) \
    do { \
      Serial.print("["); Serial.print(millis()); Serial.print("ms] "); \
      Serial.println(msg); \
    } while(0)

  #define LOGF(fmt, ...) \
    do { \
      char _buf[128]; \
      snprintf(_buf, sizeof(_buf), fmt, ##__VA_ARGS__); \
      Serial.print("["); Serial.print(millis()); Serial.print("ms] "); \
      Serial.println(_buf); \
    } while(0)

  #define LOG_STATE(s) \
    do { \
      Serial.print("["); Serial.print(millis()); \
      Serial.print("ms] >>> STATE: "); Serial.println(s); \
    } while(0)

#else
  #define LOG(msg)          do {} while(0)
  #define LOGF(fmt, ...)    do {} while(0)
  #define LOG_STATE(s)      do {} while(0)
#endif

#endif // LOGGER_H
