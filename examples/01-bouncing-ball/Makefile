ZCC ?= zcc
JNEXT ?= jnext
COMPARE ?= compare
EMULATOR = "$(JNEXT)" --no-sdcard --no-nextpi --no-esp --load build/ball.nex

.PHONY: all run test clean
all:
	mkdir -p build
	$(RM) build/ball.nex build/ball.map
	$(ZCC) +zxn -clib=sdcc_iy -m ball.c -o build/ball -subtype=nex -create-app -Cz--clean

run: all
	$(EMULATOR)

test: all
	$(RM) build/*.png
	$(EMULATOR) --headless --map build/ball.map --script tests/bounce.jds \
		--delayed-automatic-exit-frames 230
	@set -e; for edge in bottom right top left; do \
		echo "Comparing $$edge.png"; \
		$(COMPARE) -metric AE tests/$$edge.png build/$$edge.png null:; \
		echo; \
	done

clean:
	$(RM) -r build
