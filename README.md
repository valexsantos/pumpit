# PumpIt

Automatic water pump controller using dual flow sensors for Arduino Nano.

> **⚠️ Safety warning.** This project switches a pump, possibly on mains voltage,
> next to water. Mains wiring can kill. Only wire mains if you are qualified: use
> a fused, properly rated and enclosed circuit, an RCD/GFCI, keep the low-voltage
> side isolated from mains, and never leave a prototype powered and unattended.
> The software and hardware are provided "as is", without warranty (see
> [LICENSE](LICENSE)). You are responsible for your installation.

## Overview

PumpIt monitors water flow using two YF-G1 flow sensors and automatically controls a pump via relay. Supports both automatic mode (sensor-controlled) and manual mode (toggle switch bypass).

## Hardware Required

| Component | Quantity | Description |
|-----------|----------|-------------|
| Arduino Nano | 1 | Main controller |
| YF-G1 Flow Sensor | 2 | Water flow measurement |
| Relay Module | 1 | Pump on/off control |
| Toggle Switch (SPST) | 1 | Manual/auto mode selector |
| LED (red) | 1 | Motor status indicator |
| 220Ω Resistor | 1 | LED current limiting |
| Breadboard + wires | - | For connections |

## Wiring

See [docs/wiring.md](docs/wiring.md) for complete wiring diagram.

## Installation

### Prerequisites

1. Install [arduino-cli](https://arduino.github.io/arduino-cli/installation/) (recommended) and [yq](https://github.com/mikefarah/yq) (the Makefile reads `pumpit.yaml` with it)
2. Or install [PlatformIO](https://platformio.org/install/) (alternative, no `yq` needed)
3. Connect Arduino Nano via USB
4. Check your Nano bootloader: most clones use the **old** one (57600 baud, the default here). If the upload fails, switch to the new one (see [Build System](#build-system-pumpityaml))

### First Time Setup

```bash
# Install Arduino AVR core (required for arduino-cli)
make setup

# Or install PlatformIO AVR platform (if using PlatformIO)
make pio-setup
```

### Build and Upload

```bash
# Arduino CLI (recommended)
make compile       # Compile
make upload        # Upload to board
make monitor       # Open serial monitor
make upload PORT=/dev/ttyUSB0   # Override the serial port without editing the yaml

# PlatformIO (alternative)
make pio-build     # Compile
make pio-upload    # Upload to board
make pio-monitor   # Open serial monitor
```

### Tests

The decision logic (debounce, flow calculation, pump controller) lives in `include/logic.h`, has no Arduino dependency and is unit tested on the host:

```bash
make test
```

### Other Useful Commands

```bash
make port          # List available serial ports
make boards        # List Arduino AVR boards
make libs          # List installed libraries
make libs-search   # Search for a library
make help          # Show all available targets
```

## Features

- **Non-blocking motor control** — State machine prevents system freezes during motor shutdown
- **Switch debounce** — Eliminates erratic mode switching from mechanical switch bounce
- **Unit tested logic** — Debounce, flow calculation and pump decisions are tested on the host (`make test`)
- **Dual flow sensors** — Monitors two independent water lines
- **Manual/Auto modes** — Toggle switch for manual pump override

## Configuration

### Build System (pumpit.yaml)

Edit `pumpit.yaml` to configure board, port, and build settings:

```yaml
board:
  fqbn: "arduino:avr:nano:cpu=atmega328old"  # old bootloader; new: arduino:avr:nano:cpu=atmega328
  port: "/dev/cu.usbserial-110"              # Serial port
monitor:
  baud_rate: 9600               # Serial monitor baud rate
sketch: "src/main.cpp"          # Main sketch file
```

For PlatformIO, `platformio.ini` uses `nanoatmega328` (old bootloader); use `nanoatmega328new` for the new one. Keep both files in sync.

### Application (config.h)

Edit `include/config.h` to customize application behavior:

| Parameter | Default | Description |
|-----------|---------|-------------|
| `CALIBRATION_FACTOR` | 27.0 | Pulses per liter (YF-G1) |
| `FLOW_MIN_PULSES` | 1 | Minimum pulses per read interval (both sensors) to detect flow. 1 pulse/s ≈ 2.2 L/min, which is the real resolution |
| `RELAY_ON` / `RELAY_OFF` | HIGH / LOW | Relay module trigger level (swap for an active LOW module) |
| `FLOW_READ_INTERVAL` | 1000 | Flow calculation interval (ms) |
| `MOTOR_OFF_DELAY` | 2000 | Time after turning off before pulse counters are cleared (ms) |
| `DEBOUNCE_DELAY` | 50 | Switch debounce time (ms) |
| `STARTUP_BLINKS` / `BLINK_DURATION` | 6 / 250 | Startup LED sequence (count / ms per phase) |
| `SERIAL_BAUD_RATE` | 9600 | Serial monitor baud rate |

## How It Works

### Automatic Mode (Switch OPEN)

1. Flow sensors generate pulses proportional to water flow
2. Arduino counts pulses via hardware interrupts (pins D2, D3)
3. Flow rate calculated every 1 second: `(pulses / 27) * 60` = L/min
4. Pump turns ON when at least `FLOW_MIN_PULSES` pulses are counted in the interval
5. Pump turns OFF when both sensors read 0 L/min

### Manual Mode (Switch CLOSED)

- Pump is forced ON regardless of sensor readings
- Useful for priming the pump or bypassing sensors

## Flow Sensor Calibration

YF-G1 calibration factor: **27 pulses per liter**

Formula: `Frequency(Hz) = 0.45 × FlowRate(L/min)`

To calibrate for different sensors, measure pulses for a known volume and update `CALIBRATION_FACTOR` in `config.h`.

## Serial Monitor Output

```
Flow 1: 12.50 L/min | Flow 2: 0.00 L/min
Flow 1: 12.30 L/min | Flow 2: 0.00 L/min
Turning off motor...
```

## License

MIT License - see [LICENSE](LICENSE)
