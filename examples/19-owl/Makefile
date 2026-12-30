include ../../shared/compiler.mk

HOSTCC ?= cc
JNEXT ?= jnext
COMPARE ?= compare
OWL = ../../shared/owl
OUTPUT = build/19-owl
BASE = "$(JNEXT)" --no-sdcard --no-nextpi --no-esp --load $(OUTPUT).nex --map $(OUTPUT).map
EMULATOR = $(BASE) --experimental-core-30303

.PHONY: all run unit test clean
all:
	mkdir -p build
	$(RM) $(OUTPUT).nex $(OUTPUT).map
	$(HOSTCC) -std=c99 -Wall -Wextra -Werror $(OWL)/pack.c -o build/pack
	build/pack < $(OWL)/owl.txt
	$(ZCC) $(ZCCFLAGS) -pragma-define:CRT_CORE_VERSION=303003 -pragma-redirect:CRT_OTERM_FONT_8X8=_font_8x8_clairsys \
		owl.c $(OWL)/poses.asm -o $(OUTPUT) -subtype=nex -create-app -Cz--clean

run: all
	$(EMULATOR)

clean:
	$(RM) -r build

unit:
	mkdir -p build
	$(HOSTCC) -std=c99 -Wall -Wextra -Werror tests/flight_test.c -o build/flight_test
	build/flight_test

# Compare the picture above the live timings, as in Example 07.
SCENE = [640x450+0+0]
SKY = [640x256+0+0]
test: unit all
	$(RM) build/*.png
	$(EMULATOR) --headless --script tests/owl.jds --delayed-automatic-exit-frames 660
	@set -e; for pose in enter up down sun held leave clear; do \
		echo "Comparing $$pose.png"; \
		$(COMPARE) -metric AE "tests/$$pose.png$(SCENE)" "build/$$pose.png$(SCENE)" null:; \
		echo; \
	done
	@echo "Comparing the sky on the next flight"
	$(COMPARE) -metric AE "tests/up.png$(SKY)" "build/repeat.png$(SKY)" null:
	@echo
	$(BASE) --headless --script tests/legacy.jds --delayed-automatic-exit-frames 60
	@echo "Comparing the older-core message"
	$(COMPARE) -metric AE tests/legacy.png build/legacy.png null:
	@echo
