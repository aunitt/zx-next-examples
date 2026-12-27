ZCC ?= zcc
JNEXT ?= jnext
COMPARE ?= compare
EMULATOR = "$(JNEXT)" --no-sdcard --no-nextpi --no-esp --load build/group.nex

.PHONY: all run test clean
all:
	mkdir -p build
	$(RM) build/group.nex build/group.map
	$(ZCC) +zxn -clib=sdcc_iy -m group.c -o build/group -subtype=nex -create-app -Cz--clean

run: all
	$(EMULATOR)

test: all
	$(RM) build/*.png
	$(EMULATOR) --headless --map build/group.map --script tests/group.jds \
		--delayed-automatic-exit-frames 810
	@set -e; for pose in idle split right edge turn left cross home blink; do \
		echo "Comparing $$pose.png"; \
		$(COMPARE) -metric AE tests/$$pose.png build/$$pose.png null:; \
		echo; \
	done

clean:
	$(RM) -r build
