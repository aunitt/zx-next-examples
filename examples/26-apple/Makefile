OUTPUT = build/26-apple
FOX_FLAGS = -DBANKED_FOX -DSUNSET_BORDER -DBACKGROUND_MUSIC -DAY_CHIME -DBIRDSONG -DPICKUP -I.
FOX_SOURCE = ../../shared/fox_bank.c
AUDIO_SOURCE = ../../shared/sunset/sample.asm
BORDER_FLAGS = --full-border
LEGACY_SCRIPT = ../20-scrolling-owl/tests/legacy.jds
FLIGHT_FRAMES = sign approach puff collected reset
include ../../shared/owl/scrolling.mk

.PHONY: unit
unit:
	mkdir -p build
	$(HOSTCC) -std=c99 -Wall -Wextra -Werror tests/pickup_test.c -o build/pickup_test
	build/pickup_test

test: unit
	mkdir -p build/sixty
	$(RM) build/sixty/*.png
	echo 'on frame 1 do set nextreg[5] = nextreg[5] | 4 end' > build/sixty.jds
	sed 's|build/|build/sixty/|g' tests/flight.jds >> build/sixty.jds
	$(EMULATOR) $(BORDER_FLAGS) --headless --script build/sixty.jds --delayed-automatic-exit-frames 650
	@set -e; for pose in $(FLIGHT_FRAMES); do \
		echo "Comparing $$pose at 60 Hz"; \
		$(COMPARE) -metric AE "tests/$$pose.png[720x480+0+48]" build/sixty/$$pose.png null:; \
		echo; \
	done
