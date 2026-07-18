# AGV Material Delivery System

> **Autonomous Guided Vehicle (AGV)** — Industrial Exhibition Project  
> Platform: **ESP32** | Framework: **Arduino** | Environment: **Linux**

---

## Table of Contents

- [Project Overview](#project-overview)
- [Hardware Components](#hardware-components)
- [Factory Layout](#factory-layout)
- [Wiring Reference](#wiring-reference)
- [Project Structure](#project-structure)
- [Arduino CLI Setup](#arduino-cli-setup)
- [Library Installation](#library-installation)
- [Build & Upload](#build--upload)
- [Serial Monitor](#serial-monitor)
- [RFID UID Discovery](#rfid-uid-discovery)
- [Configuration](#configuration)
- [State Machine](#state-machine)
- [Tuning Guide](#tuning-guide)
- [Future Expansion](#future-expansion)

---

## Project Overview

A simplified industrial AGV that autonomously transports materials between factory stations along a black line track. The robot:

- Follows a **black line** using 3 IR sensors
- Reads **RFID tags** at each station to know its location
- Detects and avoids **obstacles** using an ultrasonic sensor
- Simulates **loading and unloading** with a servo motor
- Always travels **clockwise** — no reverse, no U-turns

---

## Hardware Components

| Component | Model | Quantity |
|---|---|---|
| Microcontroller | ESP32 Dev Board (38-pin) | 1 |
| Motor Driver | L298N H-Bridge | 1 |
| DC Gear Motors | 3V–6V Geared DC Motor | 2 |
| Robot Chassis | 2WD Smart Car Chassis | 1 |
| IR Line Sensors | 3-Channel IR Sensor Module | 1 |
| RFID Reader | MFRC522 | 1 |
| RFID Tags | Mifare 1K Cards / Key Fobs | 4 |
| Ultrasonic Sensor | HC-SR04 | 1 |
| Servo Motor | SG90 | 1 |
| Battery | 18650 Battery Pack (7.4V) | 1 |
| Power Switch | ON/OFF Toggle Switch | 1 |
| Wheels | Rubber Wheels + Caster | 1 set |

---

## Factory Layout

The robot moves on a **continuous clockwise loop** — no dead ends, no U-turns.

```
              [A — Warehouse]
                    │
   [D—Charging]─────┼─────[B—Production Line 1]
                    │
              [C — Production Line 2]
```

| Station | ID | Role |
|---|---|---|
| A | `WAREHOUSE` | Material pickup origin |
| B | `PROD_LINE1` | Delivery destination |
| C | `PROD_LINE2` | Delivery destination |
| D | `CHARGING` | Home base — mission start & end |

---

## Wiring Reference

### L298N Motor Driver → ESP32

| L298N Pin | ESP32 GPIO | Description |
|---|---|---|
| IN1 | GPIO 25 | Left motor direction |
| IN2 | GPIO 26 | Left motor direction |
| ENA | GPIO 32 | Left motor PWM speed |
| IN3 | GPIO 27 | Right motor direction |
| IN4 | GPIO 14 | Right motor direction |
| ENB | GPIO 33 | Right motor PWM speed |
| GND | GND | Common ground |
| VCC | Battery+ | Motor power (7.4V) |
| 5V out | ESP32 VIN | Optional: power ESP32 |

### IR Sensor Module → ESP32

| IR Pin | ESP32 GPIO |
|---|---|
| Left OUT | GPIO 34 |
| Center OUT | GPIO 35 |
| Right OUT | GPIO 36 |
| VCC | 3.3V |
| GND | GND |

> GPIO 34/35/36 are **input-only** on ESP32 — do not use as output.

### HC-SR04 Ultrasonic → ESP32

| HC-SR04 Pin | ESP32 GPIO |
|---|---|
| TRIG | GPIO 5 |
| ECHO | GPIO 18 |
| VCC | 5V |
| GND | GND |

### MFRC522 RFID → ESP32 (Hardware SPI)

| RFID Pin | ESP32 GPIO |
|---|---|
| SDA (SS) | GPIO 21 |
| SCK | GPIO 18 |
| MOSI | GPIO 23 |
| MISO | GPIO 19 |
| RST | GPIO 22 |
| 3.3V | 3.3V |
| GND | GND |

### SG90 Servo → ESP32

| Servo Wire | ESP32 GPIO |
|---|---|
| Signal (orange) | GPIO 13 |
| VCC (red) | 5V |
| GND (brown) | GND |

---

## Project Structure

```
AGV_Material_Delivery/
├── AGV_Material_Delivery.ino      Main sketch — setup() + loop()
├── config/
│   ├── pins.h                     All GPIO pin assignments
│   └── constants.h                Speeds, UIDs, timing, thresholds
├── motor/
│   ├── motor.h
│   └── motor.cpp                  L298N driver — forward/turn/stop
├── line_sensor/
│   ├── line_sensor.h
│   └── line_sensor.cpp            3-channel IR sensor reader
├── ultrasonic/
│   ├── ultrasonic.h
│   └── ultrasonic.cpp             HC-SR04 obstacle detection
├── rfid/
│   ├── rfid.h
│   └── rfid.cpp                   MFRC522 card UID reader
├── servo/
│   ├── servo.h
│   └── servo.cpp                  SG90 load/unload/idle control
├── station/
│   ├── station.h                  StationID enum, DeliveryJob struct
│   └── station.cpp                UID-to-station mapping
├── navigation/
│   ├── navigation.h
│   └── navigation.cpp             7-state FSM + line following
└── utils/
    └── logger.h                   Serial debug macros
```

---

## Arduino CLI Setup

### 1. Install Arduino CLI

```bash
# Download and install Arduino CLI (Linux)
curl -fsSL https://raw.githubusercontent.com/arduino/arduino-cli/master/install.sh | sh

# Move to system path
sudo mv bin/arduino-cli /usr/local/bin/

# Verify installation
arduino-cli version
```

### 2. Initialize Arduino CLI Configuration

```bash
arduino-cli config init
```

### 3. Add ESP32 Board Support

```bash
# Add Espressif ESP32 board manager URL
arduino-cli config add board_manager.additional_urls \
  https://raw.githubusercontent.com/espressif/arduino-esp32/gh-pages/package_esp32_index.json

# Update the board index
arduino-cli core update-index

# Install ESP32 core
arduino-cli core install esp32:esp32

# Verify ESP32 core is installed
arduino-cli core list
```

### 4. List Available ESP32 Boards

```bash
arduino-cli board listall esp32
```

---

## Library Installation

### Install Required Libraries

```bash
# RFID library (MFRC522)
arduino-cli lib install "MFRC522"

# Servo library for ESP32
arduino-cli lib install "ESP32Servo"

# Verify installed libraries
arduino-cli lib list
```

### Search for a Library (if needed)

```bash
arduino-cli lib search MFRC522
arduino-cli lib search ESP32Servo
```

---

## Build & Upload

### Find Your ESP32 Port

```bash
# List all connected serial devices
arduino-cli board list

# Or use dmesg to find the device
dmesg | grep ttyUSB
dmesg | grep ttyACM
```

> The ESP32 typically appears as `/dev/ttyUSB0` or `/dev/ttyACM0`.

### Fix Port Permissions (Linux)

```bash
# Add your user to the dialout group (one-time setup)
sudo usermod -aG dialout $USER

# Apply without reboot
sudo chmod 666 /dev/ttyUSB0
```

### Compile Only (no upload)

```bash
arduino-cli compile \
  --fqbn esp32:esp32:esp32 \
  AGV_Material_Delivery/
```

### Compile and Upload

```bash
arduino-cli compile \
  --fqbn esp32:esp32:esp32 \
  --upload \
  --port /dev/ttyUSB0 \
  AGV_Material_Delivery/
```

### Upload Pre-compiled Binary

```bash
arduino-cli upload \
  --fqbn esp32:esp32:esp32 \
  --port /dev/ttyUSB0 \
  AGV_Material_Delivery/
```

### Compile with Verbose Output (for debugging build errors)

```bash
arduino-cli compile \
  --fqbn esp32:esp32:esp32 \
  --verbose \
  AGV_Material_Delivery/
```

### Compile for a Specific ESP32 Variant

```bash
# Standard ESP32 Dev Module
arduino-cli compile --fqbn esp32:esp32:esp32 AGV_Material_Delivery/

# ESP32 WROOM-32
arduino-cli compile --fqbn esp32:esp32:esp32:PSRAM=disabled AGV_Material_Delivery/

# List all available ESP32 FQBNs
arduino-cli board listall | grep esp32
```

---

## Serial Monitor

### Open Serial Monitor

```bash
# Using arduino-cli monitor (Arduino CLI 0.14+)
arduino-cli monitor \
  --port /dev/ttyUSB0 \
  --config baudrate=115200

# Or use screen (built-in Linux tool)
screen /dev/ttyUSB0 115200

# Or use minicom
minicom -b 115200 -o -D /dev/ttyUSB0

# Or use picocom
picocom -b 115200 /dev/ttyUSB0
```

### Exit screen

```
Ctrl+A → then K → then Y
```

### Exit minicom / picocom

```
Ctrl+A → X
```

---

## RFID UID Discovery

Before the AGV can identify stations, you must scan each RFID card and record its UID.

### Step 1 — Enable debug mode

Open `config/constants.h` and set:

```cpp
#define AGV_DEBUG  1
```

### Step 2 — Upload and open Serial Monitor

```bash
arduino-cli compile --fqbn esp32:esp32:esp32 --upload --port /dev/ttyUSB0 AGV_Material_Delivery/
arduino-cli monitor --port /dev/ttyUSB0 --config baudrate=115200
```

### Step 3 — Scan each card

Tap each RFID card near the reader. The UID prints in the Serial Monitor:

```
[1234ms] RFID: scanned → A1:B2:C3:D4
```

### Step 4 — Update config/constants.h

```cpp
#define RFID_UID_WAREHOUSE    "A1:B2:C3:D4"   // ← your Warehouse card UID
#define RFID_UID_PROD_LINE1   "E5:F6:07:08"   // ← your Prod Line 1 card UID
#define RFID_UID_PROD_LINE2   "09:AA:BB:CC"   // ← your Prod Line 2 card UID
#define RFID_UID_CHARGING     "DD:EE:FF:00"   // ← your Charging card UID
```

### Step 5 — Re-upload firmware

```bash
arduino-cli compile --fqbn esp32:esp32:esp32 --upload --port /dev/ttyUSB0 AGV_Material_Delivery/
```

---

## Configuration

All tunable parameters are in `config/constants.h`:

| Constant | Default | Description |
|---|---|---|
| `AGV_DEBUG` | `1` | `1` = debug on, `0` = production |
| `MOTOR_BASE_SPEED` | `160` | Cruise speed (0–255) |
| `MOTOR_TURN_SPEED` | `80` | Inner wheel speed during turns |
| `MOTOR_MAX_SPEED` | `220` | Maximum allowed PWM |
| `ULTRASONIC_OBSTACLE_CM` | `20.0` | Stop if obstacle closer than this (cm) |
| `STATION_STOP_MS` | `3000` | Pause at station before servo (ms) |
| `SERVO_ACTION_MS` | `1500` | Servo travel completion time (ms) |
| `SERVO_IDLE_ANGLE` | `90` | Neutral servo position (degrees) |
| `SERVO_LOAD_ANGLE` | `10` | Loading position (degrees) |
| `SERVO_UNLOAD_ANGLE` | `10` | Unloading position (degrees) |

All GPIO pins are in `config/pins.h`.

---

## State Machine

```
┌─────────────────────────────────────────────────┐
│                    IDLE                         │
│         (waiting for startMission())            │
└────────────────────┬────────────────────────────┘
                     │ startMission(job)
                     ▼
┌─────────────────────────────────────────────────┐
│              MOVE_TO_PICKUP                     │
│    Follow line → skip other stations            │
│    Stop only when RFID == job.pickup            │
└────────────────────┬────────────────────────────┘
                     │ RFID matches pickup
                     ▼
┌─────────────────────────────────────────────────┐
│                  LOADING                        │
│    Wait 3s → servo.load() → servo.idle()        │
└────────────────────┬────────────────────────────┘
                     │ timer done
                     ▼
┌─────────────────────────────────────────────────┐
│           MOVE_TO_DESTINATION                   │
│    Follow line → skip other stations            │
│    Stop only when RFID == job.destination       │
└────────────────────┬────────────────────────────┘
                     │ RFID matches destination
                     ▼
┌─────────────────────────────────────────────────┐
│                 UNLOADING                       │
│    Wait 3s → servo.unload() → servo.idle()      │
└────────────────────┬────────────────────────────┘
                     │ timer done
                     ▼
┌─────────────────────────────────────────────────┐
│           RETURN_TO_CHARGING                    │
│    Follow line → skip other stations            │
│    Stop only when RFID == CHARGING              │
└────────────────────┬────────────────────────────┘
                     │ RFID matches CHARGING
                     ▼
┌─────────────────────────────────────────────────┐
│                 COMPLETED                       │
│         Print "MISSION COMPLETE"                │
│         Return to IDLE for next job             │
└─────────────────────────────────────────────────┘

Obstacle detected in any MOVE_TO_* state:
  → Stop motors
  → Wait until obstacle clears
  → Resume automatically
```

---

## Tuning Guide

### Motor Direction Wrong

If a wheel spins backwards, swap the motor wire connections **OR** swap pin defines:

```cpp
// config/pins.h — swap IN1/IN2 for left motor
#define PIN_MOTOR_A_IN1  26   // ← swapped
#define PIN_MOTOR_A_IN2  25   // ← swapped
```

### AGV Drifts / Doesn't Follow Line Well

Adjust `CORRECTION_FACTOR` in `navigation/navigation.cpp`:

```cpp
static const float CORRECTION_FACTOR = 80.0f;  // increase = stronger correction
```

| Symptom | Fix |
|---|---|
| Drifts, doesn't correct | Increase `CORRECTION_FACTOR` |
| Oscillates / wiggles | Decrease `CORRECTION_FACTOR` |
| Too slow overall | Increase `MOTOR_BASE_SPEED` |
| Misses turns | Decrease `MOTOR_TURN_SPEED` |

### IR Sensor Polarity Wrong

If sensors read inverted (line = HIGH instead of LOW):

```cpp
// config/constants.h
#define IR_LINE_IS_LOW  false   // ← change to false
```

---

## Future Expansion

The architecture is designed to support:

| Feature | Where to add |
|---|---|
| **Wi-Fi / MQTT** | New `comms/` module, connect in `setup()` |
| **HTTP API** | ESP32 WebServer in `comms/` module |
| **Task Queue** | Extend `DeliveryJob` into a queue in `station/` |
| **Battery Monitor** | New `battery/` module + ADC read |
| **Multiple AGVs** | MQTT broker coordination via `comms/` |
| **More Stations** | Add entries to `StationID` enum + constants |
| **SCADA Integration** | Modbus TCP or OPC-UA via `comms/` module |
| **Cloud Monitoring** | HTTPS POST from `comms/` module |

---

## License

MIT License — Free to use, modify, and distribute for educational and exhibition purposes.
