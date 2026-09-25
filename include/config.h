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

// Relay Active Level
// Optical relay modules: LOW = ON, HIGH = OFF
// Mechanical relay modules: HIGH = ON, LOW = OFF
#define RELAY_ON           LOW
#define RELAY_OFF          HIGH

// Flow Sensor Calibration (YF-G1)
// Formula: Frequency(Hz) = 0.45 * FlowRate(L/min)
// Pulses per liter: 60 * 0.45 = 27
#define CALIBRATION_FACTOR 27.0

// Flow Threshold (L/min)
// Minimum total flow to consider water is moving
#define FLOW_THRESHOLD     0.1

// Timing
#define FLOW_READ_INTERVAL 1000   // Flow calculation interval (ms)
#define SERIAL_BAUD_RATE   9600   // Serial monitor baud rate

// Startup Signal
#define STARTUP_BLINKS     6      // Number of LED blinks at startup
#define BLINK_DURATION     250    // Duration of each blink (ms)

// Motor Control
#define MOTOR_OFF_DELAY    2000   // Delay before/after turning off motor (ms)

// Switch Debounce
#define DEBOUNCE_DELAY 50    // Switch debounce time (ms)

// Sensor Failure Protection
#define SENSOR_TIMEOUT 10000  // Max time without flow before motor shutdown (ms)

#endif // CONFIG_H
