OUTPUT = build/44-fare
RIVER_FLAGS = -DWIDE_RIVER -DFERRY -DFARE -I../43-badger
include ../41-riverbank/river.mk
EXTRA_ASM += ../43-badger/ferry.asm speech.asm
VIEWS = approach price hint away full welcome jump reset
TEST_FRAMES = 2200

.PHONY: pictures conversation
all: pictures
pictures:
	mkdir -p build
	$(HOSTCC) -std=c99 -Wall -Wextra -Werror ../43-badger/pack.c -o build/pack_ferry
	build/pack_ferry > build/ferry.bin
	$(HOSTCC) -std=c99 -Wall -Wextra -Werror pack.c -o build/pack_speech
	build/pack_speech > build/speech.bin

unit: conversation
conversation:
	mkdir -p build
	$(HOSTCC) -std=c99 -Wall -Wextra -Werror tests/fare_test.c -o build/fare_test
	build/fare_test
