include ../../shared/undergrowth/tree.mk
CANOPY = ../../shared/canopy
LANE_FLAGS += -DTALL_WOOD -I$(CANOPY)
EXTRA_ASM += $(CANOPY)/canopy.asm

all: canopy
.PHONY: canopy
canopy:
	mkdir -p build
	$(HOSTCC) -std=c99 -Wall -Wextra -Werror $(CANOPY_FLAGS) $(LANE_FLAGS) $(CANOPY)/pack_canopy.c -o build/pack_canopy
	build/pack_canopy
