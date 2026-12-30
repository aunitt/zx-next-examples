OUTPUT = build/21-banks
FOX_FLAGS = -DBANKED_FOX
FOX_SOURCE = ../../shared/fox_bank.c

# The same scene and controls should produce the same pictures as 20.
FLIGHT_TESTS = ../20-scrolling-owl/tests
include ../../shared/owl/scrolling.mk

.PHONY: bank
test: bank

bank: all
	$(HOSTCC) -std=c99 -Wall -Wextra -Werror tests/check_patterns.c -o build/check_patterns
	$(RM) build/patterns.hex
	$(EMULATOR) --headless --script tests/bank.jds --delayed-automatic-exit-frames 100
	build/check_patterns < build/patterns.hex
