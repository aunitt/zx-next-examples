OUTPUT = build/30-pip
SPRITE_FLAGS = -DFOUR_BIT_FOX -I.
include ../../shared/jump/jump.mk

# Reuse 21’s pixel checker, including both extra jump drawings this time.
.PHONY: packing
test: packing
packing: all
	$(HOSTCC) -std=c99 -Wall -Wextra -Werror -DJUMPING -I../../shared/jump ../21-banked-fox/tests/check_patterns.c -o build/check_patterns
	$(RM) build/patterns.hex
	$(EMULATOR) --headless --script tests/packing.jds --delayed-automatic-exit-frames 100
	build/check_patterns < build/patterns.hex
