OUTPUT = build/41-bank
PLANT_BANK =
BIRD_ASM = ../39-bird/sample.asm
VIEWS = clearing approach bank leap return
TEST_FRAMES = 1400
include ../../shared/log/log.mk
LANE_FLAGS += -DBANKED_PROPS -DPOSITIONAL_BIRD -I../39-bird -DRIVERBANK
CANOPY_FLAGS = -I.
EXTRA_ASM += crossing.asm

.PHONY: crossing
all: crossing
crossing: tree wood
	$(HOSTCC) -std=c99 -Wall -Wextra -Werror ../39-bird/pack_call.c -lm -o build/pack_call
	build/pack_call < ../11-dac-birdsong/reply.raw > build/twitter.bin
	$(HOSTCC) -std=c99 -Wall -Wextra -Werror -DRIVERBANK ../40-river/paint.c -o build/paint_bank
	build/paint_bank
	$(HOSTCC) -std=c99 -Wall -Wextra -Werror $(LANE_FLAGS) -DFIXED_SKY -I. -I../../shared/meadow pack_lane.c -o build/pack_lane
	build/pack_lane
