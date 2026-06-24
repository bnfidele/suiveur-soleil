# Suveur Motor Stabilization Project

This project is an Arduino-based motor control system using a servo and two light sensors (LDRs). The servo moves based on the difference between left and right light readings, with smoothing and stabilization logic to reduce jitter.

## Features

- Servo control with `Servo.h`
- Light sensing using two photoresistors on analog inputs
- Exponential smoothing filter for sensor values
- Hysteresis and stability counter to ignore transient changes
- Target position tracking and gentle servo stabilization
- Optional startup servo sweep test

## Wiring

- `A0` : left LDR
- `A1` : right LDR
- `D10`: servo signal pin
- `LED_BUILTIN` : status LED

## Configuration

Project settings are stored in `platformio.ini`.

Example environment:

```ini
[env:uno]
platform = atmelavr
board = uno
framework = arduino
lib_deps = arduino-libraries/Servo@^1.3.0
```

## Usage

1. Open the project in PlatformIO.
2. Build with `platformio run`.
3. Upload with `platformio run --target upload`.

## Code Structure

- `src/main.cpp` : main application code
- `include/` : header files directory
- `lib/` : private libraries directory
- `test/` : PlatformIO test runner directory

## Notes

The servo stability routine moves the motor in small increments toward a target position, preventing abrupt changes and reducing oscillation.
