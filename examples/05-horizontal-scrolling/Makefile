ZCC ?= zcc
JNEXT ?= jnext
COMPARE ?= compare
EMULATOR = "$(JNEXT)" --no-sdcard --no-nextpi --no-esp --load build/scroll.nex

.PHONY: all run test clean
all:
	mkdir -p build
	$(RM) build/scroll.nex build/scroll.map
	$(ZCC) +zxn -clib=sdcc_iy -m scroll.c -o build/scroll -subtype=nex -create-app -Cz--clean

run: all
	$(EMULATOR)

test: all
	$(RM) build/*.png
	$(EMULATOR) --headless --map build/scroll.map --script tests/scroll.jds \
		--delayed-automatic-exit-frames 530
	@set -e; for pose in idle moving split before after last lap reverse stopped; do \
		echo "Comparing $$pose.png"; \
		$(COMPARE) -metric AE tests/$$pose.png build/$$pose.png null:; \
		echo; \
	done

clean:
	$(RM) -r build
