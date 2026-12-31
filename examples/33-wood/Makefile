EXTRA_ASM = wood.asm
OUTPUT = build/33-wood
LANE_FLAGS = -DFINITE_LANE -DWOODLAND
VIEWS = home approach threshold middle canopy deep return fence shortcut
TEST_FRAMES = 2900
include ../../shared/meadow/meadow.mk

all: wood
.PHONY: wood
wood:
	mkdir -p build
	$(HOSTCC) -std=c99 -Wall -Wextra -Werror paint.c -o build/paint
	build/paint
