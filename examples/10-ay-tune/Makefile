include ../../shared/compiler.mk

JNEXT ?= jnext
COMPARE ?= compare
OUTPUT = build/10-tune
EMULATOR = "$(JNEXT)" --no-sdcard --no-nextpi --no-esp --load $(OUTPUT).nex --map $(OUTPUT).map
SCRIPTED = $(EMULATOR) --headless --script tests/controls.jds --delayed-automatic-exit-frames 210

.PHONY: all run record test clean
all:
	mkdir -p build
	$(RM) $(OUTPUT).nex $(OUTPUT).map
	$(ZCC) $(ZCCFLAGS) -pragma-redirect:CRT_OTERM_FONT_8X8=_font_8x8_clairsys \
		tune.c -o $(OUTPUT) -subtype=nex -create-app -Cz--clean

run: all
	$(EMULATOR)

# Two passes of eight bars, 16 columns per bar and six frames per column,
# plus the initial frame while the menu is drawn.
record: all
	$(EMULATOR) --headless --delayed-automatic-exit-frames 1537 --wav-record build/tune.wav

test: all
	$(RM) build/*.png
	$(SCRIPTED)
	@for pose in playing muted paused restart; do \
		echo "Comparing $$pose.png"; \
		$(COMPARE) -metric AE tests/$$pose.png build/$$pose.png null: || exit 1; \
		echo; \
	done

clean:
	$(RM) -r build
