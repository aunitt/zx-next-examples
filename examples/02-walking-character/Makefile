include ../../shared/compiler.mk

JNEXT ?= jnext
COMPARE ?= compare
OUTPUT = build/02-walk
EMULATOR = "$(JNEXT)" --no-sdcard --no-nextpi --no-esp --load $(OUTPUT).nex

.PHONY: all run test clean
all:
	mkdir -p build
	$(RM) $(OUTPUT).nex $(OUTPUT).map
	$(ZCC) $(ZCCFLAGS) walk.c -o $(OUTPUT) -subtype=nex -create-app -Cz--clean

run: all
	$(EMULATOR)

test: all
	$(RM) build/*.png
	$(EMULATOR) --headless --map $(OUTPUT).map --script tests/walk.jds \
		--delayed-automatic-exit-frames 650
	@set -e; for pose in stride passing turn return home; do \
		echo "Comparing $$pose.png"; \
		$(COMPARE) -metric AE tests/$$pose.png build/$$pose.png null:; \
		echo; \
	done

clean:
	$(RM) -r build
