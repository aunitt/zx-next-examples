include ../../shared/compiler.mk

HOSTCC ?= cc
JNEXT ?= jnext
COMPARE ?= compare
OUTPUT = build/11-birds
EMULATOR = "$(JNEXT)" --no-sdcard --no-nextpi --no-esp --load $(OUTPUT).nex --map $(OUTPUT).map
SCRIPTED = $(EMULATOR) --headless --script tests/birds.jds --delayed-automatic-exit-frames 830

.PHONY: all run record test clean
all:
	mkdir -p build
	$(RM) $(OUTPUT).nex $(OUTPUT).map
	$(ZCC) $(ZCCFLAGS) -pragma-define:CRT_ORG_CODE=24576 \
		birds.c samples.asm -o $(OUTPUT) -subtype=nex -create-app -Cz--clean

run: all
	$(EMULATOR)

record: all
	$(RM) build/*.png build/birds.wav build/dac.csv
	$(SCRIPTED) --wav-record build/birds.wav --audio-log build/dac.csv

test: record
	$(HOSTCC) -std=c99 -Wall -Wextra -Werror tests/check_dac.c -o build/check_dac
	build/check_dac
	$(COMPARE) -metric AE tests/idle.png build/stopped.png null:
	@echo
	@for pose in idle left centre right reply; do \
		echo "Comparing $$pose.png"; \
		$(COMPARE) -metric AE tests/$$pose.png build/$$pose.png null: || exit 1; \
		echo; \
	done

clean:
	$(RM) -r build
