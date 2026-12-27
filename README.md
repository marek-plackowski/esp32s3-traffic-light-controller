# ESP32-S3 Traffic Light Controller

[![Build & Test](https://github.com/marek-plackowski/esp32s3-traffic-light-controller/actions/workflows/ci.yml/badge.svg)](https://github.com/marek-plackowski/esp32s3-traffic-light-controller/actions/workflows/ci.yml)
[![PlatformIO](https://img.shields.io/badge/PlatformIO-ESP32--S3-orange)](platformio.ini)
[![C++](https://img.shields.io/badge/C%2B%2B-17-blue)](lib/TrafficLightCore)
[![Tests](https://img.shields.io/badge/Unity%20Tests-7%20passed-brightgreen)](test)
[![License: MIT](https://img.shields.io/badge/License-MIT-yellow.svg)](LICENSE)

Non-blocking traffic light state machine with a synchronized 4-digit TM1637 countdown timer, written in modern C++ using PlatformIO and the Arduino framework.

## Key Features

- **Non-blocking Finite State Machine (FSM):** Uses overflow-safe `millis()` timing instead of blocking `delay()` calls.
- **Hardware-Agnostic Core Architecture:** Decouples pure FSM logic (`TrafficLightFSM` in `lib/TrafficLightCore`) from the ESP32 GPIO layer (`TrafficLightDriver` in `src/`).
- **Synchronized Countdown Timer:** Displays remaining phase duration in whole seconds using integer ceiling division.
- **Optimized Display Updates:** Refreshes the TM1637 display and UART logs only when the displayed second changes.
- **Native Unit Tests:** Includes 7 Unity test cases executed directly on the host PC (`pio test -e native`) covering state transitions, timer rounding, and `uint32_t` rollover safety.

## Hardware & Pinout

Built for **ESP32-S3-WROOM-1 N16R8 CAM (16 MB Flash, 8 MB Octal PSRAM)** *(configured via the `esp32-s3-devkitc-1` PlatformIO environment)*.

| Component | Pin / Signal | ESP32-S3 GPIO | Notes |
| :--- | :--- | :---: | :--- |
| Red LED | `R` (Anode +) | `GPIO 4` | Traffic light LED module (built-in resistors) |
| Yellow LED | `Y` (Anode +) | `GPIO 5` | Traffic light LED module (built-in resistors) |
| Green LED | `G` (Anode +) | `GPIO 6` | Traffic light LED module (built-in resistors) |
| TM1637 Display | `CLK` | `GPIO 7` | 4-digit 7-segment module |
| TM1637 Display | `DIO` | `GPIO 15` | 4-digit 7-segment module |
| TM1637 Display | `VCC` | `3V3` | 3.3 V logic supply |
| LED Module & TM1637 | `GND` | `GND` | Common ground rail |

### Wiring Diagram

![Wiring Diagram](docs/esp32s3-traffic-light-controller.png)

### Hardware Setup

| Prototype (Front View) | Prototype (Angle View) |
| :---: | :---: |
| ![Hardware Front](docs/hardware-1.jpg) | ![Hardware Angle](docs/hardware-2.jpg) |

### Hardware Demo

https://github.com/user-attachments/assets/d716d7ea-0bdc-4d6f-9a85-b28af495721e

## State Machine Diagram

```mermaid
stateDiagram-v2
    [*] --> RED : begin()
    RED --> RED_YELLOW : 10 s
    RED_YELLOW --> GREEN : 2 s
    GREEN --> YELLOW : 10 s
    YELLOW --> RED : 2 s
```

## Project Structure

```text
esp32s3-traffic-light-controller/
├── .github/
│   └── workflows/
│       └── ci.yml                            # GitHub Actions: native tests + ESP32-S3 build
├── docs/
│   ├── esp32s3-traffic-light-controller.png  # Wiring diagram (Cirkit Designer)
│   ├── hardware-1.jpg                        # Physical prototype (front view)
│   └── hardware-2.jpg                        # Physical prototype (angle view)
├── lib/
│   └── TrafficLightCore/
│       ├── TrafficLightFSM.h                 # Hardware-agnostic FSM & LightState enum
│       └── TrafficLightFSM.cpp               # Non-blocking FSM implementation
├── src/
│   ├── main.cpp                              # Hardware setup, display sync, main loop
│   ├── TrafficLightDriver.h                  # ESP32 GPIO driver interface
│   └── TrafficLightDriver.cpp                # GPIO output control
├── test/
│   └── test_fsm/
│       └── test_traffic_light_fsm.cpp        # Native Unity unit tests (7 test cases)
├── LICENSE                                   # MIT License
├── platformio.ini                            # ESP32-S3 N16R8 & native test environments
└── README.md
```

## Getting Started

1. Clone the repository:
   ```bash
   git clone https://github.com/marek-plackowski/esp32s3-traffic-light-controller.git
   cd esp32s3-traffic-light-controller
   ```
2. Open the project folder in **CLion** (with PlatformIO plugin) or **VS Code**.
3. Build and upload to the ESP32-S3 board:
   ```bash
   pio run -e esp32-s3-devkitc-1 --target upload
   ```
4. Open the Serial Monitor at **115200 baud** to observe state transitions and countdown logs:
   ```bash
   pio device monitor -b 115200
   ```

## Running Unit Tests

Because `TrafficLightFSM` has no dependency on `<Arduino.h>`, all unit tests run directly on your computer using PlatformIO's `native` environment and the Unity framework:

```bash
pio test -e native
```

The test suite verifies:
- initial `RED` state and outputs after `begin()`,
- no premature transition 1 ms before phase expiry,
- complete `RED → RED_YELLOW → GREEN → YELLOW → RED` cycle,
- integer ceiling rounding and safe clamping to `0` at expiry,
- `uint32_t` `millis()` rollover safety across `UINT32_MAX`,
- clean reset via `begin()` from an active state,
- phase anchoring when `update()` is called after an overshoot.

## Future Improvements

- [x] Decouple FSM logic from `<Arduino.h>` to enable native unit testing in `test/`
- [x] Add a hardware wiring schematic (Cirkit Designer) in `docs/`
- [x] Add hardware photos and demo video
- [x] Add automated GitHub Actions CI for host unit tests and ESP32-S3 firmware builds
- [ ] Add a pedestrian crossing request button handled via GPIO interrupt and software debouncing
- [ ] Scale the controller to coordinate multiple synchronized traffic lights (e.g., a 2-way or 4-way intersection)

## License

This project is licensed under the [MIT License](LICENSE).