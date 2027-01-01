OUTPUT = build/36-canopy
VIEWS = tree passed edge entering back sky branch puff
TEST_FRAMES = 1300
include ../../shared/undergrowth/tree.mk
LANE_FLAGS += -DTALL_WOOD
EXTRA_ASM += canopy.asm

all: canopy
.PHONY: canopy
canopy:
	mkdir -p build
	$(HOSTCC) -std=c99 -Wall -Wextra -Werror $(LANE_FLAGS) -I../../shared/meadow pack_canopy.c -o build/pack_canopy
	build/pack_canopy

unit: canopy wood
