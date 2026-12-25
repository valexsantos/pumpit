// PumpIt - Water Pump Controller
// Automatic water pump control using dual YF-G1 flow sensors
//
// Hardware: Arduino Nano, 2x YF-G1 flow sensors, relay module,
//           toggle switch, status LED
//
// License: MIT

#include <Arduino.h>
#include "config.h"
#include "logic.h"

// =============================================================================
// Global Variables
// =============================================================================

// Flow sensor pulse counters (volatile for interrupt access)
volatile unsigned long pulseCount1 = 0;
volatile unsigned long pulseCount2 = 0;

// Latest flow window result
bool flowActive = false;

// Motor state machine
enum MotorState {
  MOTOR_IDLE,
  MOTOR_TURNING_OFF
};

MotorState motorState = MOTOR_IDLE;
unsigned long motorOffStartTime = 0;

// Decision logic (pure, unit tested in test/test_logic.cpp)
logic::Debouncer switchDebouncer(HIGH);  // HIGH = automatic mode
logic::PumpController pump;

unsigned long lastFlowReadTime = 0;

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
  motorState = MOTOR_IDLE;
}

void turnOffMotor() {
  digitalWrite(PIN_RELAY, RELAY_OFF);
  digitalWrite(PIN_LED_MOTOR, LOW);
  motorState = MOTOR_TURNING_OFF;
  motorOffStartTime = millis();
}

void updateMotorControl() {
  if (motorState == MOTOR_TURNING_OFF &&
      millis() - motorOffStartTime >= MOTOR_OFF_DELAY) {
    // Reset pulse counters after motor shutdown
    noInterrupts();
    pulseCount1 = 0;
    pulseCount2 = 0;
    interrupts();
    motorState = MOTOR_IDLE;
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
// Flow Measurement
// =============================================================================

void readFlow(unsigned long now) {
  // Safely read and reset pulse counters
  noInterrupts();
  unsigned long p1 = pulseCount1;
  unsigned long p2 = pulseCount2;
  pulseCount1 = 0;
  pulseCount2 = 0;
  interrupts();

  unsigned long window = now - lastFlowReadTime;
  lastFlowReadTime = now;
  flowActive = (p1 + p2) >= FLOW_MIN_PULSES;

  Serial.print("Flow 1: ");
  Serial.print(logic::flowRate(p1, CALIBRATION_FACTOR, window));
  Serial.print(" L/min | Flow 2: ");
  Serial.print(logic::flowRate(p2, CALIBRATION_FACTOR, window));
  Serial.println(" L/min");
}

// =============================================================================
// Setup
// =============================================================================

void setup() {
  Serial.begin(SERIAL_BAUD_RATE);

  // Configure motor control pins.
  // Write the OFF level BEFORE switching to OUTPUT: the pin would otherwise
  // drive LOW for an instant, which turns an active LOW relay ON at boot.
  digitalWrite(PIN_RELAY, RELAY_OFF);
  pinMode(PIN_RELAY, OUTPUT);
  digitalWrite(PIN_LED_MOTOR, LOW);
  pinMode(PIN_LED_MOTOR, OUTPUT);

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

  // Discard pulses counted during startup and start the first flow window
  noInterrupts();
  pulseCount1 = 0;
  pulseCount2 = 0;
  interrupts();
  lastFlowReadTime = millis();
}

// =============================================================================
// Main Loop
// =============================================================================

void loop() {
  unsigned long now = millis();

  updateMotorControl();
  bool manualMode =
      (switchDebouncer.update(digitalRead(PIN_SWITCH), now, DEBOUNCE_DELAY) == LOW);

  if (now - lastFlowReadTime >= FLOW_READ_INTERVAL) {
    readFlow(now);
  }

  switch (pump.update(flowActive, manualMode)) {
    case logic::PumpController::TURN_ON:
      turnOnMotor();
      break;
    case logic::PumpController::TURN_OFF:
      Serial.println("Turning off motor...");
      turnOffMotor();
      break;
    default:
      break;
  }
}
