include ../../shared/compiler.mk

JNEXT ?= jnext
COMPARE ?= compare
OUTPUT = build/03-player
EMULATOR = "$(JNEXT)" --no-sdcard --no-nextpi --no-esp --load $(OUTPUT).nex

.PHONY: all run test clean
all:
	mkdir -p build
	$(RM) $(OUTPUT).nex $(OUTPUT).map
	$(ZCC) $(ZCCFLAGS) player.c -o $(OUTPUT) -subtype=nex -create-app -Cz--clean

run: all
	$(EMULATOR)

test: all
	$(RM) build/*.png
	$(EMULATOR) --headless --map $(OUTPUT).map --script tests/player.jds \
		--delayed-automatic-exit-frames 810
	@set -e; for pose in idle right both left blink edge joy-right joy-left; do \
		echo "Comparing $$pose.png"; \
		$(COMPARE) -metric AE tests/$${pose#joy-}.png build/$$pose.png null:; \
		echo; \
	done

clean:
	$(RM) -r build
