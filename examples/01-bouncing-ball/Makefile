include ../../shared/compiler.mk

JNEXT ?= jnext
COMPARE ?= compare
OUTPUT = build/01-ball
EMULATOR = "$(JNEXT)" --no-sdcard --no-nextpi --no-esp --load $(OUTPUT).nex

.PHONY: all run test clean
all:
	mkdir -p build
	$(RM) $(OUTPUT).nex $(OUTPUT).map
	$(ZCC) $(ZCCFLAGS) ball.c -o $(OUTPUT) -subtype=nex -create-app -Cz--clean

run: all
	$(EMULATOR)

test: all
	$(RM) build/*.png
	$(EMULATOR) --headless --map $(OUTPUT).map --script tests/bounce.jds \
		--delayed-automatic-exit-frames 230
	@set -e; for edge in bottom right top left; do \
		echo "Comparing $$edge.png"; \
		$(COMPARE) -metric AE tests/$$edge.png build/$$edge.png null:; \
		echo; \
	done

clean:
	$(RM) -r build
