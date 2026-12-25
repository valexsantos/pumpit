# Changelog

## Unreleased

### Fixed
- Manual mode never activated: the switch debounce kept restarting its timer.
- The sensor timeout never triggered (dead code); removed.
- Relay output could pulse at boot on active LOW modules.
- Flow rate now uses the measured window instead of assuming exactly 1 s.
- `upload_speed` was unused and the arduino-cli and PlatformIO targets pointed at different bootloaders.

### Changed
- `FLOW_THRESHOLD` (L/min) replaced by `FLOW_MIN_PULSES`, which is what was effectively applied.
- `SENSOR_TIMEOUT` removed (it could never trigger).
- Relay defaults to active HIGH.
- Decision logic extracted to `include/logic.h` with host unit tests (`make test`) and CI.

### Added
- Safety warnings, CHANGELOG, GitHub Actions workflow.
