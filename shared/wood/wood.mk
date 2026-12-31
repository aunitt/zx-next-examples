WOOD = ../../shared/wood
EXTRA_ASM = $(WOOD)/wood.asm
LANE_FLAGS = -DFINITE_LANE -DWOODLAND -I$(WOOD)
include ../../shared/meadow/meadow.mk

all: wood
.PHONY: wood
wood:
	mkdir -p build
	$(HOSTCC) -std=c99 -Wall -Wextra -Werror $(WOOD)/paint.c -o build/paint
	build/paint
