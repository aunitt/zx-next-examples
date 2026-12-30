OUTPUT = build/22-edge
FOX_FLAGS = -DBANKED_FOX -DSUNSET_BORDER -I.
FOX_SOURCE = ../../shared/fox_bank.c
BORDER_FLAGS = --full-border

# The old 640x512 picture sits inside JNEXT's 720x576 capture at 50 Hz.
FLIGHT_TESTS = ../20-scrolling-owl/tests
PLAY_AREA = [640x512+32+32]
include ../../shared/owl/scrolling.mk

test:
	@echo "Comparing the complete 50 Hz picture including the border"
	$(COMPARE) -metric AE tests/sun.png build/sun.png null:
	@echo
	$(EMULATOR) $(BORDER_FLAGS) --headless --script tests/sixty.jds --delayed-automatic-exit-frames 450
	@echo "Comparing the 720x480 area shown at 60 Hz"
	$(COMPARE) -metric AE "tests/sun.png[720x480+0+48]" build/sixty.png null:
	@echo
