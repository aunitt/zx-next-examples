include ../../shared/compiler.mk

JNEXT ?= jnext
COMPARE ?= compare
OUTPUT = build/17-copper
EMULATOR = "$(JNEXT)" --no-sdcard --no-nextpi --no-esp --load $(OUTPUT).nex --map $(OUTPUT).map

.PHONY: all run test clean
all:
	mkdir -p build
	$(RM) $(OUTPUT).nex $(OUTPUT).map
	$(ZCC) $(ZCCFLAGS) copper.c -o $(OUTPUT) -subtype=nex -create-app -Cz--clean

run: all
	$(EMULATOR)

test: all
	$(RM) build/*.png
	$(EMULATOR) --headless --script tests/copper.jds --delayed-automatic-exit-frames 500
	@set -e; for pose in sunset stepped original restored cabin bands resumed; do \
		case "$$pose" in restored) ref=sunset ;; *) ref=$$pose ;; esac; \
		echo "Comparing $$pose.png"; \
		$(COMPARE) -metric AE tests/$$ref.png build/$$pose.png null:; \
		echo; \
	done

clean:
	$(RM) -r build
