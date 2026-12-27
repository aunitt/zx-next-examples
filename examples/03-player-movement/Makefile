ZCC ?= zcc
JNEXT ?= jnext
COMPARE ?= compare
EMULATOR = "$(JNEXT)" --no-sdcard --no-nextpi --no-esp --load build/player.nex

.PHONY: all run test clean
all:
	mkdir -p build
	$(RM) build/player.nex build/player.map
	$(ZCC) +zxn -clib=sdcc_iy -m player.c -o build/player -subtype=nex -create-app -Cz--clean

run: all
	$(EMULATOR)

test: all
	$(RM) build/*.png
	$(EMULATOR) --headless --map build/player.map --script tests/player.jds \
		--delayed-automatic-exit-frames 760
	@set -e; for pose in idle right both left blink edge joy-right joy-left; do \
		echo "Comparing $$pose.png"; \
		$(COMPARE) -metric AE tests/$${pose#joy-}.png build/$$pose.png null:; \
		echo; \
	done

clean:
	$(RM) -r build
