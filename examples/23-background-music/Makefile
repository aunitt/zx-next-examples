OUTPUT = build/23-music
FOX_FLAGS = -DBANKED_FOX -DSUNSET_BORDER -DBACKGROUND_MUSIC -I.
FOX_SOURCE = ../../shared/fox_bank.c
BORDER_FLAGS = --full-border
FLIGHT_TESTS = ../20-scrolling-owl/tests
FLIGHT_SCRIPT = build/flight.jds
PLAY_AREA = [640x512+32+32]
BORDER_TESTS = ../22-sunset-border/tests
include ../../shared/owl/scrolling.mk

# Exercise the real music interrupt during the existing owl flight.
flight: $(FLIGHT_SCRIPT)
$(FLIGHT_SCRIPT): tests/music.jds $(FLIGHT_TESTS)/flight.jds
	mkdir -p build
	cat $^ > $@

.PHONY: unit
unit:
	mkdir -p build
	$(HOSTCC) -std=c99 -Wall -Wextra -Werror tests/raster_test.c -o build/raster_test
	build/raster_test

test: unit
	$(COMPARE) -metric AE $(BORDER_TESTS)/sun.png build/sun.png null:
	@echo
	$(EMULATOR) $(BORDER_FLAGS) --headless --script $(BORDER_TESTS)/sixty.jds --delayed-automatic-exit-frames 450
	$(COMPARE) -metric AE "$(BORDER_TESTS)/sun.png[720x480+0+48]" build/sixty.png null:
	@echo

# Follow the same route without the pause test for an uninterrupted recording.
.PHONY: record
record: all
	$(EMULATOR) $(BORDER_FLAGS) --headless --script $(FLIGHT_TESTS)/flight.jds \
		--delayed-automatic-exit-frames 1300 --wav-record build/music.wav --audio-log build/music.csv
