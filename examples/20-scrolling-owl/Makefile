include ../../shared/compiler.mk

HOSTCC ?= cc
JNEXT ?= jnext
COMPARE ?= compare
OWL = ../../shared/owl
OUTPUT = build/20-flight
BASE = "$(JNEXT)" --no-sdcard --no-nextpi --no-esp --load $(OUTPUT).nex --map $(OUTPUT).map
EMULATOR = $(BASE) --experimental-core-30303

# Leave room above the combined scene and owl for the stack. Optimise
# the Z80 code and omit the heap, since all buffers are statically sized.
OPTIONS = -SO3 -pragma-define:CLIB_MALLOC_HEAP_SIZE=0

.PHONY: all run unit test clean
all:
	mkdir -p build
	$(RM) $(OUTPUT).nex $(OUTPUT).map
	$(HOSTCC) -std=c99 -Wall -Wextra -Werror $(OWL)/pack.c -o build/pack
	build/pack < $(OWL)/owl.txt
	$(ZCC) $(ZCCFLAGS) $(OPTIONS) -pragma-define:CRT_CORE_VERSION=303003 -pragma-redirect:CRT_OTERM_FONT_8X8=_font_8x8_clairsys \
		flight.c $(OWL)/poses.asm -o $(OUTPUT) -subtype=nex -create-app -Cz--clean

run: all
	$(EMULATOR)

clean:
	$(RM) -r build

unit:
	mkdir -p build
	$(HOSTCC) -std=c99 -Wall -Wextra -Werror tests/wrap_test.c -o build/wrap_test
	build/wrap_test

test: unit all
	$(RM) build/*.png
	$(EMULATOR) --headless --script tests/flight.jds --delayed-automatic-exit-frames 1300
	$(BASE) --headless --script tests/legacy.jds --delayed-automatic-exit-frames 60
	@set -e; for pose in split sun held lap hidden ridges reverse clear legacy; do \
		echo "Comparing $$pose.png"; \
		$(COMPARE) -metric AE tests/$$pose.png build/$$pose.png null:; \
		echo; \
	done
