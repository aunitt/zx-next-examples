include ../../shared/wood/wood.mk
PLANTS = ../../shared/undergrowth
LANE_FLAGS += -DUNDERGROWTH -I$(PLANTS)
EXTRA_ASM += $(PLANTS)/plants.asm

all: plants
.PHONY: plants
plants:
	mkdir -p build
	$(HOSTCC) -std=c99 -Wall -Wextra -Werror $(PLANTS)/pack.c -o build/pack
	build/pack
