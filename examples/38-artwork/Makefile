OUTPUT = build/38-art
VIEWS = approach short stopped rise above landed reverse back puff
TEST_FRAMES = 750
TEST_DIR = ../37-log/tests
include ../../shared/log/log.mk
LANE_FLAGS += -DBANKED_PROPS

.PHONY: bank
test: bank

bank: all
	$(HOSTCC) -std=c99 -Wall -Wextra -Werror tests/check_patterns.c -o build/check_patterns
	$(RM) build/patterns.hex
	$(EMULATOR) --headless --script tests/bank.jds --delayed-automatic-exit-frames 180
	build/check_patterns < build/patterns.hex
