# Wiring Diagram - PumpIt

## Pin Connections (Arduino Nano)

| Component | Pin | Arduino Pin | Notes |
|-----------|-----|-------------|-------|
| Flow Sensor 1 | Signal | D2 | Interrupt pin, INPUT_PULLUP |
| Flow Sensor 2 | Signal | D3 | Interrupt pin, INPUT_PULLUP |
| Toggle Switch | One terminal | D4 | Other terminal to GND |
| Relay Module | IN | D5 | VCC to 5V, GND to GND |
| Status LED | Anode (+) | D6 | Through 220Ω resistor |
| Flow Sensors | VCC | 5V | Red wires |
| Flow Sensors | GND | GND | Black wires |
| Relay Module | VCC | 5V | |
| Relay Module | GND | GND | |
| Status LED | Cathode (-) | GND | |

## ASCII Wiring Diagram

```
Arduino Nano
┌─────────────────────┐
│                     │
│  D2 ────────────────┼─── Flow Sensor 1 (Signal)
│  D3 ────────────────┼─── Flow Sensor 2 (Signal)
│  D4 ────────────────┼─── Toggle Switch ─── GND
│  D5 ────────────────┼─── Relay Module IN
│  D6 ───[220Ω]───────┼─── LED (+) ─── GND
│                     │
│  5V ────────────────┼─── Sensor VCC, Relay VCC
│  GND ───────────────┼─── Sensor GND, Relay GND
│                     │
└─────────────────────┘
```

## Component Details

### YF-G1 Flow Sensors
- Operating voltage: 5V-12V (powered by Arduino 5V)
- Output: Square wave pulse signal
- Calibration: 27 pulses per liter
- Mount inline with water tubing

### Relay Module
- Must be optical relay (active LOW) or mechanical relay (active HIGH)
- Configure in `config.h`: `RELAY_ON` / `RELAY_OFF`

### Toggle Switch
- SPST (Single Pole, Single Throw)
- Uses internal pull-up resistor (INPUT_PULLUP)
- OPEN = Automatic mode, CLOSED = Manual mode

## Notes

1. Flow sensors must be mounted vertically for accurate readings
2. Use separate power supply for pump motor if >500mA
3. Add flyback diode if using mechanical relay
