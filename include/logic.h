#ifndef LOGIC_H
#define LOGIC_H

// =============================================================================
// Pure logic (no Arduino dependencies) so it can be unit tested on the host:
//   make test
// =============================================================================

namespace logic {

// Debounces a digital input. A new reading only becomes the stable value after
// it has stayed unchanged for `delayMs`.
class Debouncer {
 public:
  explicit Debouncer(bool initial) : stable_(initial), raw_(initial), changedAt_(0) {}

  bool update(bool reading, unsigned long now, unsigned long delayMs) {
    if (reading != raw_) {
      raw_ = reading;
      changedAt_ = now;
    } else if (reading != stable_ && now - changedAt_ >= delayMs) {
      stable_ = reading;
    }
    return stable_;
  }

 private:
  bool stable_;
  bool raw_;
  unsigned long changedAt_;
};

// Flow rate in L/min from the pulses counted during `windowMs`.
inline float flowRate(unsigned long pulses, float pulsesPerLiter, unsigned long windowMs) {
  if (windowMs == 0 || pulsesPerLiter <= 0.0f) return 0.0f;
  return ((float)pulses / pulsesPerLiter) * (60000.0f / (float)windowMs);
}

// Decides when the pump must be on or off.
//  - Manual mode forces the pump on.
//  - Auto mode: on while there is flow, off when the flow stops.
class PumpController {
 public:
  enum Action { NONE, TURN_ON, TURN_OFF };

  PumpController() : running_(false) {}

  Action update(bool flowActive, bool manual) {
    bool wanted = manual || flowActive;
    if (wanted == running_) return NONE;
    running_ = wanted;
    return wanted ? TURN_ON : TURN_OFF;
  }

  bool running() const { return running_; }

 private:
  bool running_;
};

}  // namespace logic

#endif  // LOGIC_H
