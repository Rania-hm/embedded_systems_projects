# ESP32 MPU6050 Vibration Monitoring System

An embedded vibration-monitoring system built with an ESP32 and MPU6050
inertial measurement unit.

The system acquires accelerometer, gyroscope, and temperature data through
I2C, filters sensor measurements, detects abnormal motion, and classifies
the system into NORMAL, WARNING, or ALARM states.

## Objectives

The project was developed to practice:

- ESP32 GPIO programming
- I2C communication
- MPU6050 interfacing
- Sensor calibration
- Raw sensor data processing
- Moving-average filtering
- Accelerometer and gyroscope calculations
- State-machine design
- Fault persistence
- Non-blocking timing with millis()
- Modular C/C++ embedded software architecture

## Hardware

| Component | Purpose |
|---|---|
| ESP32 | Main microcontroller |
| MPU6050 | Accelerometer + gyroscope + temperature |
| LED | NORMAL indication |
| LED | WARNING indication |
| LED | ALARM indication |
| Resistors | LED current limiting |

## Connections

### MPU6050 → ESP32

| MPU6050 | ESP32 |
|---|---|
| VCC | 3.3V |
| GND | GND |
| SDA | SDA |
| SCL | SCL |

### Status LEDs

| State | ESP32 GPIO |
|---|---:|
| NORMAL | GPIO25 |
| WARNING | GPIO26 |
| ALARM | GPIO27 |

Each LED is connected through a current-limiting resistor.

## System Architecture

```text
             MPU6050
                │
                │ I2C
                ↓
              ESP32
                │
                ↓
          Sensor Driver
                │
                ↓
          Unit Conversion
                │
                ↓
             Filter
                │
                ↓
       Sensor Calculations
                │
                ↓
          Fault Detection
                │
                ↓
         State Machine
          /     |     \
         /      |      \
     NORMAL  WARNING  ALARM
       │        │       │
       ↓        ↓       ↓
     LED25    LED26    LED27