ZCC ?= zcc
JNEXT ?= jnext
COMPARE ?= compare
EMULATOR = "$(JNEXT)" --no-sdcard --no-nextpi --no-esp --load build/walk.nex

.PHONY: all run test clean
all:
	mkdir -p build
	$(RM) build/walk.nex build/walk.map
	$(ZCC) +zxn -clib=sdcc_iy -m walk.c -o build/walk -subtype=nex -create-app -Cz--clean

run: all
	$(EMULATOR)

test: all
	$(RM) build/*.png
	$(EMULATOR) --headless --map build/walk.map --script tests/walk.jds \
		--delayed-automatic-exit-frames 580
	@set -e; for pose in stride passing turn return home; do \
		echo "Comparing $$pose.png"; \
		$(COMPARE) -metric AE tests/$$pose.png build/$$pose.png null:; \
		echo; \
	done

clean:
	$(RM) -r build
