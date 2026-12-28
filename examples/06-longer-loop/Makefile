include ../../shared/compiler.mk

JNEXT ?= jnext
COMPARE ?= compare
OUTPUT = build/06-loop
EMULATOR = "$(JNEXT)" --no-sdcard --no-nextpi --no-esp --load $(OUTPUT).nex

.PHONY: all run test clean
all:
	mkdir -p build
	$(RM) $(OUTPUT).nex $(OUTPUT).map
	$(ZCC) $(ZCCFLAGS) loop.c -o $(OUTPUT) -subtype=nex -create-app -Cz--clean

run: all
	$(EMULATOR)

test: all
	$(RM) build/*.png
	$(EMULATOR) --headless --map $(OUTPUT).map --script tests/loop.jds \
		--delayed-automatic-exit-frames 980
	@set -e; for pose in idle strip hidden cabin screen reverse lap home undo; do \
		echo "Comparing $$pose.png"; \
		case "$$pose" in lap|home|undo) ref=idle ;; *) ref=$$pose ;; esac; \
		$(COMPARE) -metric AE tests/$$ref.png build/$$pose.png null:; \
		echo; \
	done

clean:
	$(RM) -r build
