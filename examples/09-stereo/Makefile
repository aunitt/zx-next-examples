include ../../shared/compiler.mk

HOSTCC ?= cc
JNEXT ?= jnext
COMPARE ?= compare
OUTPUT = build/09-stereo
EMULATOR = "$(JNEXT)" --no-sdcard --no-nextpi --no-esp --load $(OUTPUT).nex --map $(OUTPUT).map
SCRIPTED = $(EMULATOR) --headless --script tests/stereo.jds --delayed-automatic-exit-frames 300

.PHONY: all run record test clean
all:
	mkdir -p build
	$(RM) $(OUTPUT).nex $(OUTPUT).map
	$(ZCC) $(ZCCFLAGS) -pragma-redirect:CRT_OTERM_FONT_8X8=_font_8x8_clairsys \
		stereo.c -o $(OUTPUT) -subtype=nex -create-app -Cz--clean

run: all
	$(EMULATOR)

record: all
	$(RM) build/*.png build/stereo.wav build/registers.csv
	$(SCRIPTED) --wav-record build/stereo.wav --audio-log build/registers.csv

test: record
	$(HOSTCC) -std=c99 -Wall -Wextra -Werror tests/check_stereo.c -o build/check_stereo
	build/check_stereo build/stereo.wav
	$(EMULATOR) --headless --script tests/interrupt.jds --delayed-automatic-exit-frames 85
	@echo "Comparing replaced.png with right.png"
	$(COMPARE) -metric AE tests/right.png build/replaced.png null:
	@echo "Comparing stopped.png with idle.png"
	$(COMPARE) -metric AE tests/idle.png build/stopped.png null:
	@echo
	@for pose in idle left centre right walk; do \
		echo "Comparing $$pose.png"; \
		$(COMPARE) -metric AE tests/$$pose.png build/$$pose.png null: || exit 1; \
		echo; \
	done

clean:
	$(RM) -r build
