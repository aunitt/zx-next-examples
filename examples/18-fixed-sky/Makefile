include ../../shared/compiler.mk

JNEXT ?= jnext
COMPARE ?= compare
OUTPUT = build/18-sky
EMULATOR = "$(JNEXT)" --no-sdcard --no-nextpi --no-esp --load $(OUTPUT).nex --map $(OUTPUT).map

.PHONY: all run test clean
all:
	mkdir -p build
	$(RM) $(OUTPUT).nex $(OUTPUT).map
	$(ZCC) $(ZCCFLAGS) sky.c -o $(OUTPUT) -subtype=nex -create-app -Cz--clean

run: all
	$(EMULATOR)

test: all
	$(RM) build/*.png
	$(EMULATOR) --headless --script tests/sky.jds --delayed-automatic-exit-frames 1300
	@set -e; for pose in start walk peak clear ridges cabin lap two reverse matched; do \
		case "$$pose" in two) ref=walk ;; *) ref=$$pose ;; esac; \
		echo "Comparing $$pose.png"; \
		$(COMPARE) -metric AE tests/$$ref.png build/$$pose.png null:; \
		echo; \
	done

clean:
	$(RM) -r build
