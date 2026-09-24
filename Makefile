.PHONY: build upload monitor clean size

build:
	pio run

upload:
	pio run --target upload

monitor:
	pio device monitor

clean:
	pio run --target clean

size:
	pio run --target size
