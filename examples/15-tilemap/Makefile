include ../../shared/compiler.mk

HOSTCC ?= cc
JNEXT ?= jnext
COMPARE ?= compare
OUTPUT = build/15-tilemap
EMULATOR = "$(JNEXT)" --no-sdcard --no-nextpi --no-esp --load $(OUTPUT).nex --map $(OUTPUT).map

.PHONY: all run test unit clean
all:
	mkdir -p build
	$(RM) $(OUTPUT).nex $(OUTPUT).map
	$(ZCC) $(ZCCFLAGS) tilemap.c -o $(OUTPUT) -subtype=nex -create-app -Cz--clean

run: all
	$(EMULATOR)

unit:
	mkdir -p build
	$(HOSTCC) -std=c99 -Wall -Wextra -Werror tests/tiles_test.c -o build/tiles_test
	build/tiles_test

test: unit all
	$(RM) build/*.png
	$(EMULATOR) --headless --script tests/tiles.jds --delayed-automatic-exit-frames 1200
	@set -e; for pose in idle seven eight nine cabin backdrop restored edge reverse pine clearing lap home; do \
		case "$$pose" in lap|home) ref=idle ;; *) ref=$$pose ;; esac; \
		echo "Comparing $$pose.png"; \
		$(COMPARE) -metric AE tests/$$ref.png build/$$pose.png null:; \
		echo; \
	done

clean:
	$(RM) -r build
