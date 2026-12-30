include ../../shared/compiler.mk

HOSTCC ?= cc
JNEXT ?= jnext
COMPARE ?= compare
OUTPUT = build/16-parallax
EMULATOR = "$(JNEXT)" --no-sdcard --no-nextpi --no-esp --load $(OUTPUT).nex --map $(OUTPUT).map

.PHONY: all run test unit clean
all:
	mkdir -p build
	$(RM) $(OUTPUT).nex $(OUTPUT).map
	$(ZCC) $(ZCCFLAGS) parallax.c -o $(OUTPUT) -subtype=nex -create-app -Cz--clean

run: all
	$(EMULATOR)

unit:
	mkdir -p build
	$(HOSTCC) -std=c99 -Wall -Wextra -Werror tests/parallax_test.c -o build/parallax_test
	build/parallax_test

test: unit all
	$(RM) build/*.png
	$(EMULATOR) --headless --script tests/parallax.jds --delayed-automatic-exit-frames 1600
	@set -e; for pose in idle start half before lap two full reverse wrap sky restored; do \
		case "$$pose" in two) ref=start ;; *) ref=$$pose ;; esac; \
		echo "Comparing $$pose.png"; \
		$(COMPARE) -metric AE tests/$$ref.png build/$$pose.png null:; \
		echo; \
	done

clean:
	$(RM) -r build
