include ../../shared/compiler.mk

JNEXT ?= jnext
COMPARE ?= compare
OUTPUT = build/12-interrupt
EMULATOR = "$(JNEXT)" --no-sdcard --no-nextpi --no-esp --load $(OUTPUT).nex --map $(OUTPUT).map
SCRIPTED = $(EMULATOR) --headless --script tests/controls.jds --delayed-automatic-exit-frames 910

.PHONY: all run test clean
all:
	mkdir -p build
	$(RM) $(OUTPUT).nex $(OUTPUT).map
	$(ZCC) $(ZCCFLAGS) -pragma-redirect:CRT_OTERM_FONT_8X8=_font_8x8_clairsys \
		interrupt.c -o $(OUTPUT) -subtype=nex -create-app -Cz--clean

run: all
	$(EMULATOR)

test: all
	$(RM) build/*.png
	$(SCRIPTED)
	@for pose in playing paused skipped cleared; do \
		echo "Comparing $$pose.png"; \
		$(COMPARE) -metric AE tests/$$pose.png build/$$pose.png null: || exit 1; \
		echo; \
	done

clean:
	$(RM) -r build
