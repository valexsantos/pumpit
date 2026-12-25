#ifndef CONFIG_H
#define CONFIG_H

// =============================================================================
// Hardware Configuration - PumpIt Water Pump Controller
// =============================================================================

// Pin Definitions (Arduino Nano)
#define PIN_SENSOR_1       2    // Flow sensor 1 signal (interrupt pin)
#define PIN_SENSOR_2       3    // Flow sensor 2 signal (interrupt pin)
#define PIN_SWITCH         4    // Manual/auto toggle switch (INPUT_PULLUP)
#define PIN_RELAY          5    // Pump relay control
#define PIN_LED_MOTOR      6    // Motor status LED (red)

// Relay Active Level (depends on the trigger level of your relay MODULE)
// Active HIGH module: HIGH = ON, LOW = OFF   (default)
// Active LOW module:  LOW = ON,  HIGH = OFF  (swap the two values below)
// Note: setup() writes the OFF level before configuring the pin as output, so
// active LOW modules do not pulse the pump at boot.
#define RELAY_ON           HIGH
#define RELAY_OFF          LOW

// Flow Sensor Calibration (YF-G1)
// Formula: Frequency(Hz) = 0.45 * FlowRate(L/min)
// Pulses per liter: 60 * 0.45 = 27
#define CALIBRATION_FACTOR 27.0

// Flow detection
// Minimum pulses (both sensors, per read interval) to consider water moving.
// 1 pulse/s is about 2.2 L/min with the YF-G1, so this is the real resolution.
#define FLOW_MIN_PULSES    1

// Timing
#define FLOW_READ_INTERVAL 1000   // Flow calculation interval (ms)
#define SERIAL_BAUD_RATE   9600   // Serial monitor baud rate

// Startup Signal
#define STARTUP_BLINKS     6      // Number of LED blinks at startup
#define BLINK_DURATION     250    // Duration of each blink (ms)

// Motor Control
#define MOTOR_OFF_DELAY    2000   // Time after turning off before pulse counters are cleared (ms)

// Switch Debounce
#define DEBOUNCE_DELAY     50     // Switch debounce time (ms)

#endif // CONFIG_H
