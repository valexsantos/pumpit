# PumpIt

Automatic water pump controller using dual flow sensors for Arduino Nano.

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

1. Install [arduino-cli](https://arduino.github.io/arduino-cli/installation/) (recommended)
2. Or install [PlatformIO](https://platformio.org/install/) (alternative)
3. Connect Arduino Nano via USB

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

# PlatformIO (alternative)
make pio-build     # Compile
make pio-upload    # Upload to board
make pio-monitor   # Open serial monitor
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
- **Sensor failure protection** — Automatically shuts off motor if no flow detected for 10 seconds
- **Dual flow sensors** — Monitors two independent water lines
- **Manual/Auto modes** — Toggle switch for manual pump override

## Configuration

### Build System (pumpit.yaml)

Edit `pumpit.yaml` to configure board, port, and build settings:

```yaml
board:
  fqbn: "arduino:avr:nano"      # Board type
  port: "/dev/cu.usbserial-110" # Serial port
  upload_speed: 57600           # Upload baud rate
monitor:
  baud_rate: 9600               # Serial monitor baud rate
sketch: "src/main.cpp"          # Main sketch file
```

### Application (config.h)

Edit `include/config.h` to customize application behavior:

| Parameter | Default | Description |
|-----------|---------|-------------|
| `CALIBRATION_FACTOR` | 27.0 | Pulses per liter (YF-G1) |
| `FLOW_THRESHOLD` | 0.1 | Minimum flow to start pump (L/min) |
| `RELAY_ON` | LOW | Relay active level (LOW for optical, HIGH for mechanical) |
| `SERIAL_BAUD_RATE` | 9600 | Serial monitor baud rate |
| `DEBOUNCE_DELAY` | 50 | Switch debounce time (ms) |
| `SENSOR_TIMEOUT` | 10000 | Max time without flow before motor shutdown (ms) |

## How It Works

### Automatic Mode (Switch OPEN)

1. Flow sensors generate pulses proportional to water flow
2. Arduino counts pulses via hardware interrupts (pins D2, D3)
3. Flow rate calculated every 1 second: `(pulses / 27) * 60` = L/min
4. Pump turns ON when total flow > 0.1 L/min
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