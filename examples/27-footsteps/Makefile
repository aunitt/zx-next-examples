OUTPUT = build/27-steps
FOX_FLAGS = -DBANKED_FOX -DSUNSET_BORDER -DBACKGROUND_MUSIC -DAY_CHIME -DBIRDSONG -DPICKUP -DFOOTSTEPS -I.
FOX_SOURCE = ../../shared/fox_bank.c
AUDIO_SOURCE = ../../shared/sunset/sample.asm
BORDER_FLAGS = --full-border
LEGACY_SCRIPT = ../20-scrolling-owl/tests/legacy.jds
FLIGHT_TESTS = ../26-apple/tests
FLIGHT_FRAMES = sign approach puff collected reset
FLIGHT_SCRIPT = build/mix.jds
FLIGHT_FLAGS = --wav-record build/walk.wav
include ../../shared/owl/scrolling.mk

flight: $(FLIGHT_SCRIPT)
$(FLIGHT_SCRIPT): $(FLIGHT_TESTS)/flight.jds tests/mix.jds
	mkdir -p build
	cat $^ > $@

.PHONY: unit
unit:
	mkdir -p build
	$(HOSTCC) -std=c99 -Wall -Wextra -Werror tests/contact_test.c -o build/contact_test
	build/contact_test

build/sixty.jds: tests/stereo.jds Makefile
	mkdir -p build
	echo 'on frame 1 do set nextreg[5] = nextreg[5] | 4 end' > $@
	echo 'on frame 140 do assert (nextreg[5] & 4) == 4 "60 Hz" end' >> $@
	cat $< >> $@

test: unit build/sixty.jds
	$(HOSTCC) -std=c99 -Wall -Wextra -Werror tests/check_walk.c -o build/check_walk
	$(EMULATOR) --headless --script tests/stereo.jds --wav-record build/solo.wav --delayed-automatic-exit-frames 480
	build/check_walk build/solo.wav
	$(EMULATOR) --headless --script build/sixty.jds --wav-record build/sixty.wav --delayed-automatic-exit-frames 480
	build/check_walk build/sixty.wav
