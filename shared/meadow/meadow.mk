include ../../shared/compiler.mk

HOSTCC ?= cc
TEST_FRAMES ?= 800
TEST_DIR ?= tests
JNEXT ?= jnext
COMPARE ?= compare
BIRD_ASM ?= ../../shared/sunset/sample.asm
FLAGS = -DBANKED_FOX -DSUNSET_BORDER -DBACKGROUND_MUSIC -DAY_CHIME -DBIRDSONG \
        -DPICKUP -DFOOTSTEPS -DJUMPING -DFOUR_BIT_FOX -DMULTI_APPLE
EMULATOR = "$(JNEXT)" --no-sdcard --no-nextpi --no-esp --full-border --load $(OUTPUT).nex --map $(OUTPUT).map

.PHONY: all run test unit clean
all:
	mkdir -p build
	$(RM) $(OUTPUT).nex $(OUTPUT).map
	$(ZCC) $(ZCCFLAGS) -SO3 -pragma-define:CLIB_MALLOC_HEAP_SIZE=0 $(FLAGS) $(LANE_FLAGS) -I. -I../../shared/meadow -I../../shared/jump \
		../../shared/meadow/meadow.c ../../shared/fox_bank.c $(BIRD_ASM) $(EXTRA_ASM) -o $(OUTPUT) -subtype=nex -create-app -Cz--clean

run: all
	$(EMULATOR)

clean:
	$(RM) -r build

unit:
	mkdir -p build
	$(HOSTCC) -std=c99 -Wall -Wextra -Werror $(LANE_FLAGS) -I. -I../../shared/meadow $(TEST_DIR)/meadow_test.c -o build/meadow_test
	build/meadow_test

test: all unit
	mkdir -p build/sixty
	$(RM) build/*.png build/sixty/*.png
	$(EMULATOR) --headless $(AUDIO_50) --script $(TEST_DIR)/meadow.jds --delayed-automatic-exit-frames $(TEST_FRAMES)
	echo 'on frame 1 do set nextreg[5] = nextreg[5] | 4 end' > build/sixty.jds
	sed 's|build/|build/sixty/|g' $(TEST_DIR)/meadow.jds >> build/sixty.jds
	$(EMULATOR) --headless $(AUDIO_60) --script build/sixty.jds --delayed-automatic-exit-frames $(TEST_FRAMES)
	$(CHECK_AUDIO)
	@set -e; for view in $(VIEWS); do \
		echo "Comparing $$view at 50 Hz"; \
		$(COMPARE) -metric AE $(TEST_DIR)/$$view.png build/$$view.png null:; \
		echo; echo "Comparing $$view at 60 Hz"; \
		$(COMPARE) -metric AE "$(TEST_DIR)/$$view.png[720x480+0+48]" build/sixty/$$view.png null:; \
		echo; \
	done
