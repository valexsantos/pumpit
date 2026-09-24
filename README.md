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

1. Install [PlatformIO](https://platformio.org/install) (CLI or VS Code extension)
2. Connect Arduino Nano via USB

### Build and Upload

```bash
# Using Makefile
make build        # Compile
make upload       # Upload to board
make monitor      # Open serial monitor

# Or using PlatformIO directly
pio run           # Compile
pio run --target upload  # Upload
pio device monitor       # Monitor
```

## Configuration

Edit `include/config.h` to customize:

| Parameter | Default | Description |
|-----------|---------|-------------|
| `CALIBRATION_FACTOR` | 27.0 | Pulses per liter (YF-G1) |
| `FLOW_THRESHOLD` | 0.1 | Minimum flow to start pump (L/min) |
| `RELAY_ON` | LOW | Relay active level (LOW for optical, HIGH for mechanical) |
| `SERIAL_BAUD_RATE` | 9600 | Serial monitor baud rate |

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