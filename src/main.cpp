// PumpIt - Water Pump Controller
// Automatic water pump control using dual YF-G1 flow sensors
//
// Hardware: Arduino Nano, 2x YF-G1 flow sensors, relay module,
//           toggle switch, status LED
//
// License: MIT

#include <Arduino.h>
#include "config.h"

// =============================================================================
// Global Variables
// =============================================================================

// Flow sensor pulse counters (volatile for interrupt access)
volatile unsigned long pulseCount1 = 0;
volatile unsigned long pulseCount2 = 0;

// Flow rates (L/min)
float flowRate1 = 0.0;
float flowRate2 = 0.0;
float flowRateTotal = 0.0;

// Motor state machine
enum MotorState {
  MOTOR_IDLE,
  MOTOR_TURNING_OFF
};

MotorState motorState = MOTOR_IDLE;
unsigned long motorOffStartTime = 0;
bool motorRunning = false;

// Switch debounce
bool lastSwitchState = HIGH;
unsigned long lastSwitchChangeTime = 0;

// Timing variables
unsigned long lastFlowReadTime = 0;
unsigned long lastFlowActiveTime = 0;

// =============================================================================
// Interrupt Service Routines
// =============================================================================

void countPulses1() {
  pulseCount1++;
}

void countPulses2() {
  pulseCount2++;
}

// =============================================================================
// Motor Control Functions
// =============================================================================

void turnOnMotor() {
  digitalWrite(PIN_RELAY, RELAY_ON);
  digitalWrite(PIN_LED_MOTOR, HIGH);
  motorRunning = true;
  motorState = MOTOR_IDLE;
}

void turnOffMotor() {
  Serial.println("Turning off motor...");
  digitalWrite(PIN_RELAY, RELAY_OFF);
  digitalWrite(PIN_LED_MOTOR, LOW);
  motorRunning = false;
  motorState = MOTOR_TURNING_OFF;
  motorOffStartTime = millis();
}

void updateMotorControl() {
  if (motorState == MOTOR_TURNING_OFF) {
    if (millis() - motorOffStartTime >= MOTOR_OFF_DELAY) {
      // Reset pulse counters after motor shutdown
      noInterrupts();
      pulseCount1 = 0;
      pulseCount2 = 0;
      interrupts();
      motorState = MOTOR_IDLE;
    }
  }
}

// =============================================================================
// Startup Signal
// =============================================================================

void startupSignal() {
  for (int i = 0; i < STARTUP_BLINKS; i++) {
    digitalWrite(PIN_LED_MOTOR, HIGH);
    delay(BLINK_DURATION);
    digitalWrite(PIN_LED_MOTOR, LOW);
    delay(BLINK_DURATION);
  }
}

// =============================================================================
// Switch Debounce
// =============================================================================

bool readSwitchDebounced() {
  bool currentState = digitalRead(PIN_SWITCH);
  if (currentState != lastSwitchState) {
    lastSwitchChangeTime = millis();
    // Don't update lastSwitchState here
  }
  if (millis() - lastSwitchChangeTime >= DEBOUNCE_DELAY) {
    lastSwitchState = currentState;  // Update stable state after delay
    return currentState;
  }
  return lastSwitchState;  // Return previous stable state during debounce
}

// =============================================================================
// Setup
// =============================================================================

void setup() {
  Serial.begin(SERIAL_BAUD_RATE);

  // Configure motor control pins
  pinMode(PIN_RELAY, OUTPUT);
  digitalWrite(PIN_RELAY, RELAY_OFF);
  pinMode(PIN_LED_MOTOR, OUTPUT);
  digitalWrite(PIN_LED_MOTOR, LOW);

  // Configure switch with internal pull-up
  // HIGH = automatic mode, LOW = manual mode
  pinMode(PIN_SWITCH, INPUT_PULLUP);

  // Configure flow sensor pins and attach interrupts
  pinMode(PIN_SENSOR_1, INPUT_PULLUP);
  pinMode(PIN_SENSOR_2, INPUT_PULLUP);
  attachInterrupt(digitalPinToInterrupt(PIN_SENSOR_1), countPulses1, RISING);
  attachInterrupt(digitalPinToInterrupt(PIN_SENSOR_2), countPulses2, RISING);

  // Run startup LED sequence
  startupSignal();

  // Initialize timing
  lastFlowReadTime = millis();
  lastFlowActiveTime = millis();
}

// =============================================================================
// Main Loop
// =============================================================================

void loop() {
  unsigned long currentTime = millis();

  // Update motor state machine
  updateMotorControl();
  bool manualMode = (readSwitchDebounced() == LOW);

  // --- Flow Calculation (runs every 1 second) ---
  if (currentTime - lastFlowReadTime > FLOW_READ_INTERVAL) {
    // Safely read and reset pulse counters
    noInterrupts();
    unsigned long p1 = pulseCount1;
    unsigned long p2 = pulseCount2;
    pulseCount1 = 0;
    pulseCount2 = 0;
    interrupts();

    // Calculate flow rate in L/min for each sensor
    // Formula: (pulses / calibration_factor) * 60
    flowRate1 = ((float)p1 / CALIBRATION_FACTOR) * 60.0;
    flowRate2 = ((float)p2 / CALIBRATION_FACTOR) * 60.0;
    flowRateTotal = flowRate1 + flowRate2;

    // Debug output
    Serial.print("Flow 1: ");
    Serial.print(flowRate1);
    Serial.print(" L/min | Flow 2: ");
    Serial.print(flowRate2);
    Serial.println(" L/min");

    // Turn off motor if no flow detected (and not in manual mode)
    if (flowRate1 == 0 && flowRate2 == 0 && !manualMode && motorRunning) {
      turnOffMotor();
    }

    lastFlowReadTime = currentTime;

    // Update last active time if flow is detected
    if (flowRateTotal > FLOW_THRESHOLD) {
      lastFlowActiveTime = currentTime;
    }

    // Sensor failure protection: shut off motor if no flow for too long
    if (motorRunning && flowRateTotal == 0 && !manualMode) {
      if (currentTime - lastFlowActiveTime > SENSOR_TIMEOUT) {
        Serial.println("Sensor timeout - turning off motor...");
        turnOffMotor();
      }
    }
  }

  // --- Motor Control Logic ---
  if ((flowRateTotal > FLOW_THRESHOLD || manualMode) && !motorRunning) {
    turnOnMotor();
  }
}
