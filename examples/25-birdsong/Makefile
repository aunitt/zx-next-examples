OUTPUT = build/25-bird
FOX_FLAGS = -DBANKED_FOX -DSUNSET_BORDER -DBACKGROUND_MUSIC -DAY_CHIME -DBIRDSONG
FOX_SOURCE = ../../shared/fox_bank.c
AUDIO_SOURCE = ../../shared/sunset/sample.asm
BORDER_FLAGS = --full-border
FLIGHT_TESTS = ../20-scrolling-owl/tests
FLIGHT_SCRIPT = build/flight.jds
FLIGHT_FLAGS = --audio-log build/traces/50.csv
PLAY_AREA = [640x512+32+32]
BORDER_TESTS = ../22-sunset-border/tests
include ../../shared/owl/scrolling.mk

# Keep the large per-scanline logs out of the screenshot download.
flight: $(FLIGHT_SCRIPT) build/traces
build/traces:
	mkdir -p $@

$(FLIGHT_SCRIPT): tests/bird.jds ../24-ay-chime/tests/chime.jds $(FLIGHT_TESTS)/flight.jds
	mkdir -p build
	cat $^ > $@

build/sixty.jds: tests/bird.jds ../24-ay-chime/tests/chime.jds $(BORDER_TESTS)/sixty.jds
	mkdir -p build
	cat $^ > $@

test: build/sixty.jds
	$(COMPARE) -metric AE $(BORDER_TESTS)/sun.png build/sun.png null:
	@echo
	$(EMULATOR) $(BORDER_FLAGS) --headless --script build/sixty.jds --delayed-automatic-exit-frames 450 \
		--wav-record build/bird.wav --audio-log build/traces/60.csv
	$(COMPARE) -metric AE "$(BORDER_TESTS)/sun.png[720x480+0+48]" build/sixty.png null:
	@echo
	$(HOSTCC) -std=c99 -Wall -Wextra -Werror tests/check_bird.c -o build/check_bird
	build/check_bird build/traces/50.csv 311
	build/check_bird build/traces/60.csv 264
