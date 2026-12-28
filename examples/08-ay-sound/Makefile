include ../../shared/compiler.mk

JNEXT ?= jnext
COMPARE ?= compare
OUTPUT = build/08-sound
EMULATOR = "$(JNEXT)" --no-sdcard --no-nextpi --no-esp --load $(OUTPUT).nex --map $(OUTPUT).map
SCRIPTED = $(EMULATOR) --headless --script tests/sound.jds --delayed-automatic-exit-frames 250

.PHONY: all run record test clean
all:
	mkdir -p build
	$(RM) $(OUTPUT).nex $(OUTPUT).map
	$(ZCC) $(ZCCFLAGS) -pragma-redirect:CRT_OTERM_FONT_8X8=_font_8x8_clairsys \
		sound.c -o $(OUTPUT) -subtype=nex -create-app -Cz--clean

run: all
	$(EMULATOR)

record: all
	$(SCRIPTED) --wav-record build/effects.wav --audio-log build/registers.csv

test: all
	$(RM) build/*.png
	$(SCRIPTED)
	@for pose in idle jump leaves; do \
		echo "Comparing $$pose.png"; \
		$(COMPARE) -metric AE tests/$$pose.png build/$$pose.png null: || exit 1; \
		echo; \
	done

clean:
	$(RM) -r build
