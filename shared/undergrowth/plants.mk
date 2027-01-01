include ../../shared/wood/wood.mk
PLANTS = ../../shared/undergrowth
LANE_FLAGS += -DUNDERGROWTH -I$(PLANTS)
PLANT_BANK ?= $(PLANTS)/plants.asm
EXTRA_ASM += $(PLANT_BANK)

all: plants
.PHONY: plants
plants:
	mkdir -p build
	$(HOSTCC) -std=c99 -Wall -Wextra -Werror $(PLANTS)/pack.c -o build/pack
	build/pack
