// Host unit tests for include/logic.h. Run with: make test
#include <cassert>
#include <climits>
#include <cstdio>

#include "logic.h"

using logic::Debouncer;
using logic::PumpController;

static void testDebounceAcceptsStableChange() {
  Debouncer d(true);
  bool out = true;
  for (unsigned long t = 0; t < 200; t++) out = d.update(true, t, 50);
  assert(out == true);
  // Switch closes at t=200 and stays closed (regression: used to never change).
  for (unsigned long t = 200; t < 249; t++) assert(d.update(false, t, 50) == true);
  assert(d.update(false, 250, 50) == false);
  assert(d.update(false, 1000, 50) == false);
}

static void testDebounceIgnoresBounce() {
  Debouncer d(true);
  unsigned long t = 100;
  for (int i = 0; i < 10; i++) {  // bounces faster than the debounce delay
    d.update(false, t, 50);
    t += 5;
    d.update(true, t, 50);
    t += 5;
  }
  assert(d.update(true, t + 100, 50) == true);
}

static void testDebounceClosedAtBoot() {
  Debouncer d(true);
  assert(d.update(false, 0, 50) == true);
  assert(d.update(false, 50, 50) == false);
}

static void testDebounceMillisRollover() {
  Debouncer d(true);
  unsigned long t = ULONG_MAX - 20;
  d.update(false, t, 50);
  assert(d.update(false, t + 49, 50) == true);
  assert(d.update(false, t + 50, 50) == false);  // wraps past 0
}

static void testFlowRate() {
  assert(logic::flowRate(27, 27.0f, 1000) > 59.99f);
  assert(logic::flowRate(27, 27.0f, 1000) < 60.01f);
  assert(logic::flowRate(0, 27.0f, 1000) == 0.0f);
  assert(logic::flowRate(27, 27.0f, 2000) > 29.99f);  // longer window, lower rate
  assert(logic::flowRate(10, 27.0f, 0) == 0.0f);
}

static void testAutoStartStop() {
  PumpController c;
  assert(c.update(false, false) == PumpController::NONE);
  assert(c.update(true, false) == PumpController::TURN_ON);
  assert(c.update(true, false) == PumpController::NONE);
  assert(c.update(false, false) == PumpController::TURN_OFF);
  assert(c.update(false, false) == PumpController::NONE);
}

static void testManualForcesOn() {
  PumpController c;
  assert(c.update(false, true) == PumpController::TURN_ON);
  assert(c.update(false, true) == PumpController::NONE);
  assert(c.running());
  assert(c.update(false, false) == PumpController::TURN_OFF);  // back to auto, no flow
}

static void testManualToAutoKeepsRunningWithFlow() {
  PumpController c;
  assert(c.update(true, true) == PumpController::TURN_ON);
  assert(c.update(true, false) == PumpController::NONE);
}

int main() {
  testDebounceAcceptsStableChange();
  testDebounceIgnoresBounce();
  testDebounceClosedAtBoot();
  testDebounceMillisRollover();
  testFlowRate();
  testAutoStartStop();
  testManualForcesOn();
  testManualToAutoKeepsRunningWithFlow();
  std::puts("All tests passed.");
  return 0;
}
