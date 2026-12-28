include ../../shared/compiler.mk

JNEXT ?= jnext
COMPARE ?= compare
OUTPUT = build/07-timing
EMULATOR = "$(JNEXT)" --no-sdcard --no-nextpi --no-esp --experimental-core-30303 --load $(OUTPUT).nex --map $(OUTPUT).map

.PHONY: all run test clean
all:
	mkdir -p build
	$(RM) $(OUTPUT).nex $(OUTPUT).map
	$(ZCC) $(ZCCFLAGS) timing.c -o $(OUTPUT) -subtype=nex -create-app -Cz--clean

run: all
	$(EMULATOR) --script watch.jds

# JNEXT renders at 2x. Compare the scene above the badges (row 225)
# so a one-tick timing change does not invalidate the artwork.
SCENE = [640x450+0+0]
test: all
	$(RM) build/*.png
	$(EMULATOR) --headless --script tests/timing.jds --delayed-automatic-exit-frames 1310
	@echo "Comparing idle.png"
	$(COMPARE) -metric AE tests/idle.png build/idle.png null:
	@echo
	@set -e; for pose in cpu dma lap home reverse; do \
		case "$$pose" in cpu|dma) ref=cabin ;; *) ref=idle ;; esac; \
		echo "Comparing $$pose.png"; \
		$(COMPARE) -metric AE "tests/$$ref.png$(SCENE)" "build/$$pose.png$(SCENE)" null:; \
		echo; \
	done

clean:
	$(RM) -r build
