include ../../shared/compiler.mk

HOSTCC ?= cc
JNEXT ?= jnext
COMPARE ?= compare
OUTPUT = build/40-river
EMULATOR = "$(JNEXT)" --no-sdcard --no-nextpi --no-esp --full-border --load $(OUTPUT).nex --map $(OUTPUT).map

.PHONY: all run test art clean
all: art
	$(RM) $(OUTPUT).nex $(OUTPUT).map
	$(ZCC) $(ZCCFLAGS) -SO3 river.c picture.asm -o $(OUTPUT) -subtype=nex -create-app -Cz--clean

art:
	mkdir -p build
	$(HOSTCC) -std=c99 -Wall -Wextra -Werror paint.c -o build/paint
	build/paint

run: all
	$(EMULATOR)

clean:
	$(RM) -r build

.PHONY: unit
unit:
	mkdir -p build
	$(HOSTCC) -std=c99 -Wall -Wextra -Werror tests/waves_test.c -o build/waves_test
	build/waves_test

test: all unit
	mkdir -p build/sixty
	$(RM) build/*.png build/sixty/*.png
	$(EMULATOR) --headless --script tests/river.jds --delayed-automatic-exit-frames 160
	echo 'on frame 1 do set nextreg[5] = nextreg[5] | 4 end' > build/sixty.jds
	sed 's|build/|build/sixty/|g' tests/river.jds >> build/sixty.jds
	$(EMULATOR) --headless --script build/sixty.jds --delayed-automatic-exit-frames 160
	@set -e; for view in flow drift still open broad; do \
		echo "Comparing $$view at 50 Hz"; \
		$(COMPARE) -metric AE tests/$$view.png build/$$view.png null:; \
		echo; echo "Comparing $$view at 60 Hz"; \
		$(COMPARE) -metric AE "tests/$$view.png[720x480+0+48]" build/sixty/$$view.png null:; \
		echo; \
	done
