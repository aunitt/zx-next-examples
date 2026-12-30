include ../../shared/compiler.mk

HOSTCC ?= cc
JNEXT ?= jnext
COMPARE ?= compare
OWL = ../../shared/owl
FLIGHT_TESTS ?= tests
LEGACY_SCRIPT ?= $(FLIGHT_TESTS)/legacy.jds
FLIGHT_FRAMES ?= split sun held lap hidden ridges reverse clear
FLIGHT_SCRIPT ?= $(FLIGHT_TESTS)/flight.jds
BASE = "$(JNEXT)" --no-sdcard --no-nextpi --no-esp --load $(OUTPUT).nex --map $(OUTPUT).map
EMULATOR = $(BASE) --experimental-core-30303

# Leave room above the combined scene and owl for the stack. Optimise
# the Z80 code and omit the heap, since all buffers are statically sized.
OPTIONS = -SO3 -pragma-define:CLIB_MALLOC_HEAP_SIZE=0

.PHONY: all run test clean
all:
	mkdir -p build
	$(RM) $(OUTPUT).nex $(OUTPUT).map
	$(HOSTCC) -std=c99 -Wall -Wextra -Werror $(OWL)/pack.c -o build/pack
	build/pack < $(OWL)/owl.txt
	$(ZCC) $(ZCCFLAGS) $(OPTIONS) $(FOX_FLAGS) -pragma-define:CRT_CORE_VERSION=303003 -pragma-redirect:CRT_OTERM_FONT_8X8=_font_8x8_clairsys \
		$(OWL)/scrolling.c $(FOX_SOURCE) $(AUDIO_SOURCE) $(OWL)/poses.asm -o $(OUTPUT) -subtype=nex -create-app -Cz--clean

run: all
	$(EMULATOR) $(BORDER_FLAGS)

clean:
	$(RM) -r build

.PHONY: flight
test: flight

flight: all
	$(RM) build/*.png
	$(EMULATOR) $(BORDER_FLAGS) --headless --script $(FLIGHT_SCRIPT) --delayed-automatic-exit-frames 1300 $(FLIGHT_FLAGS)
	$(BASE) --headless --script $(LEGACY_SCRIPT) --delayed-automatic-exit-frames 60
	@set -e; for pose in $(FLIGHT_FRAMES); do \
		echo "Comparing $$pose.png"; \
		$(COMPARE) -metric AE $(FLIGHT_TESTS)/$$pose.png "build/$$pose.png$(PLAY_AREA)" null:; \
		echo; \
	done
	@echo "Comparing the older-core message"
	$(COMPARE) -metric AE tests/legacy.png build/legacy.png null:
	@echo
