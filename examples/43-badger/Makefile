OUTPUT = build/43-badger
RIVER_FLAGS = -DWIDE_RIVER -DFERRY
include ../41-riverbank/river.mk
EXTRA_ASM += ferry.asm
VIEWS = approach bank blink leap return home

.PHONY: ferry
all: ferry
ferry:
	mkdir -p build
	$(HOSTCC) -std=c99 -Wall -Wextra -Werror pack.c -o build/pack_ferry
	build/pack_ferry > build/ferry.bin
