OUTPUT = build/28-move
FOX_FLAGS = -DBANKED_FOX -DSUNSET_BORDER -DBACKGROUND_MUSIC -DAY_CHIME -DBIRDSONG -DPICKUP -DFOOTSTEPS -DMOMENTUM -I.
FOX_SOURCE = ../../shared/fox_bank.c
AUDIO_SOURCE = ../../shared/sunset/sample.asm
BORDER_FLAGS = --full-border
LEGACY_SCRIPT = ../20-scrolling-owl/tests/legacy.jds
FLIGHT_FRAMES = start ramp coast brake snap pickup
include ../../shared/owl/scrolling.mk

.PHONY: unit
unit:
	mkdir -p build
	$(HOSTCC) -std=c99 -Wall -Wextra -Werror tests/motion_test.c -o build/motion_test
	build/motion_test

test: unit
	mkdir -p build/sixty
	$(RM) build/sixty/*.png
	echo 'on frame 1 do set nextreg[5] = nextreg[5] | 4 end' > build/sixty.jds
	echo 'on frame 120 do assert (nextreg[5] & 4) == 4 "60 Hz" end' >> build/sixty.jds
	sed 's|build/|build/sixty/|g' tests/flight.jds >> build/sixty.jds
	$(EMULATOR) $(BORDER_FLAGS) --headless --script build/sixty.jds --delayed-automatic-exit-frames 650
	@set -e; for pose in $(FLIGHT_FRAMES); do \
		echo "Comparing $$pose at 60 Hz"; \
		$(COMPARE) -metric AE "tests/$$pose.png[720x480+0+48]" build/sixty/$$pose.png null:; \
		echo; \
	done
