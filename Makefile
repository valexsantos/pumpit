# =============================================================================
# PumpIt Build System
# =============================================================================
# Dual build system: PlatformIO (pio-*) and Arduino CLI (direct targets)
#
# Usage:
#   make compile          # Compile with arduino-cli (reads pumpit.yaml)
#   make upload           # Upload with arduino-cli
#   make monitor          # Open serial monitor
#   make pio-build        # Compile with PlatformIO
#   make pio-upload       # Upload with PlatformIO
#   make test             # Host unit tests (needs only a C++ compiler)
#   make help             # Show all targets
#
# Requirements: arduino-cli + mikefarah yq (https://github.com/mikefarah/yq)
# for the Arduino CLI targets; PlatformIO for pio-*; g++/clang++ for test.
# Override the serial port without editing the yaml:  make upload PORT=/dev/ttyUSB0

# =============================================================================
# Configuration (reads from pumpit.yaml)
# =============================================================================

YAML      := pumpit.yaml
YQ        := yq

# Arduino CLI config (from YAML). Recursive (=) so yq only runs when a target
# actually uses the value (help, test and pio-* work without yq).
# -r prints raw strings with both mikefarah and kislyuk yq.
FQBN      = $(shell $(YQ) -r '.board.fqbn' $(YAML))
PORT      = $(shell $(YQ) -r '.board.port' $(YAML))
MONITOR_BD= $(shell $(YQ) -r '.monitor.baud_rate' $(YAML))
SKETCH    = $(shell $(YQ) -r '.sketch' $(YAML))
BUILD_DIR = $(shell $(YQ) -r '.build_dir' $(YAML))

# Arduino CLI binary
CLI       := arduino-cli

# =============================================================================
# Arduino CLI Targets (reads pumpit.yaml)
# =============================================================================

.PHONY: all compile prepare-sketch upload monitor clean size setup port boards \
        boards-search boards-installed dist-info test libs libs-search \
        libs-install libs-remove libs-update help

all: help

# --- Build -------------------------------------------------------------------
# arduino-cli requires .ino files in a directory matching the sketch name.
# We create a temporary build structure from src/main.cpp.

SKETCH_NAME := main
SKETCH_BUILD_DIR = $(BUILD_DIR)/$(SKETCH_NAME)

compile: prepare-sketch
	@echo "==> Compiling for $(FQBN)..."
	$(CLI) compile \
		--fqbn "$(FQBN)" \
		--build-path "$(BUILD_DIR)/compiled" \
		"$(SKETCH_BUILD_DIR)"
	@echo "==> Build complete."

prepare-sketch:
	@mkdir -p "$(SKETCH_BUILD_DIR)"
	@cp "$(SKETCH)" "$(SKETCH_BUILD_DIR)/$(SKETCH_NAME).ino"
	@cp -r include/* "$(SKETCH_BUILD_DIR)/" 2>/dev/null || true

# --- Upload ------------------------------------------------------------------

upload: compile
	@echo "==> Uploading to $(PORT)..."
	$(CLI) upload \
		--fqbn "$(FQBN)" \
		--port "$(PORT)" \
		--input-dir "$(BUILD_DIR)/compiled"
	@echo "==> Upload complete."

# --- Serial Monitor ----------------------------------------------------------

monitor:
	$(CLI) monitor --port "$(PORT)" --config baudrate=$(MONITOR_BD)

# --- Setup (install Arduino AVR core) ----------------------------------------

setup:
	@echo "==> Updating board index..."
	$(CLI) core update-index
	@echo "==> Installing Arduino AVR core..."
	$(CLI) core install arduino:avr
	@echo "==> Setup complete."

# --- Port Discovery ----------------------------------------------------------

port:
	@echo "==> Available serial ports:"
	@$(CLI) board list

# --- Library Management ------------------------------------------------------

libs:
	@$(CLI) lib list

libs-search:
	@read -p "Search query: " q; \
	$(CLI) lib search "$$q"

libs-install:
	@read -p "Library name: " lib; \
	$(CLI) lib install "$$lib"

libs-remove:
	@$(CLI) lib list | awk 'NR>2 {print NR-2": "$$1}' ; \
	read -p "Number to remove: " n; \
	lib=$$($(CLI) lib list | awk 'NR>2 && NR-2=='$$n' {print $$1}'); \
	if [ -n "$$lib" ]; then \
		$(CLI) lib uninstall "$$lib" && echo "Removed $$lib"; \
	else \
		echo "Invalid selection."; \
	fi

libs-update:
	$(CLI) lib update --check

# --- Board Discovery ---------------------------------------------------------

boards:
	@$(CLI) board listall | grep -i "avr\|nano\|uno"

boards-search:
	@read -p "Search query: " q; \
	$(CLI) board listall "$$q"

boards-installed:
	$(CLI) board listall

# --- Utility -----------------------------------------------------------------

clean:
	rm -rf "$(BUILD_DIR)"
	@echo "==> Clean."

size: compile
	@$(CLI) compile \
		--fqbn "$(FQBN)" \
		--build-path "$(BUILD_DIR)/compiled" \
		"$(SKETCH_BUILD_DIR)" 2>&1 | grep -E "RAM|Flash|Sketch|bytes"

dist-info:
	@echo "FQBN:        $(FQBN)"
	@echo "Port:        $(PORT)"
	@echo "Monitor baud: $(MONITOR_BD)"
	@echo "Sketch:      $(SKETCH)"
	@echo "Build dir:   $(BUILD_DIR)"

# =============================================================================
# Host unit tests (logic in include/logic.h, no Arduino needed)
# =============================================================================

CXX ?= c++

test:
	@mkdir -p build
	$(CXX) -std=c++11 -Wall -Wextra -Werror -Iinclude test/test_logic.cpp -o build/test_logic
	./build/test_logic

# =============================================================================
# PlatformIO Targets (reads platformio.ini)
# =============================================================================

.PHONY: pio-build pio-upload pio-monitor pio-clean pio-size pio-setup

pio-build:
	pio run

pio-upload:
	pio run --target upload

pio-monitor:
	pio device monitor

pio-clean:
	pio run --target clean

pio-size:
	pio run --target size

pio-setup:
	@echo "==> Installing PlatformIO AVR platform..."
	pio pkg install -g -l "platformio/framework-arduino-avr"
	@echo "==> Setup complete."

# =============================================================================
# Help
# =============================================================================

help:
	@echo "PumpIt Build System"
	@echo ""
	@echo "Arduino CLI Targets (reads pumpit.yaml):"
	@echo "  make compile       Compile the sketch"
	@echo "  make upload        Compile and upload via USB"
	@echo "  make monitor       Open serial monitor ($(MONITOR_BD) baud)"
	@echo "  make setup         Install Arduino AVR core"
	@echo "  make clean         Remove build artifacts"
	@echo "  make size          Show sketch size info"
	@echo "  make port          List serial ports"
	@echo "  make dist-info     Show project configuration"
	@echo "  make test          Run host unit tests"
	@echo ""
	@echo "Library Management:"
	@echo "  make libs          List installed libraries"
	@echo "  make libs-search   Search for a library"
	@echo "  make libs-install  Install a library"
	@echo "  make libs-remove   Remove a library (interactive)"
	@echo "  make libs-update   Check for library updates"
	@echo ""
	@echo "Board Discovery:"
	@echo "  make boards        List Arduino AVR boards"
	@echo "  make boards-search Search boards by name"
	@echo "  make boards-installed  List all installed boards"
	@echo ""
	@echo "PlatformIO Targets (reads platformio.ini):"
	@echo "  make pio-build     Compile with PlatformIO"
	@echo "  make pio-upload    Upload with PlatformIO"
	@echo "  make pio-monitor   Serial monitor with PlatformIO"
	@echo "  make pio-clean     Clean PlatformIO build"
	@echo "  make pio-size      Show size with PlatformIO"
	@echo "  make pio-setup     Install PlatformIO AVR platform"
	@echo ""
	@echo "  make help          This help"
	@echo ""
	@echo "Config: $(YAML)  (override with e.g. make upload PORT=/dev/ttyUSB0)"
