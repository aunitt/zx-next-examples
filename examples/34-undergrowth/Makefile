OUTPUT = build/34-plants
VIEWS = meadow thinning edge fade wood bands restored clearing
TEST_FRAMES = 850
include ../../shared/wood/wood.mk
LANE_FLAGS += -DUNDERGROWTH
EXTRA_ASM += plants.asm

all: plants
.PHONY: plants
plants:
	mkdir -p build
	$(HOSTCC) -std=c99 -Wall -Wextra -Werror pack.c -o build/pack
	build/pack
