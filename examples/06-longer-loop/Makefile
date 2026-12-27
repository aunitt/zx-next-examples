ZCC ?= zcc
JNEXT ?= jnext
COMPARE ?= compare
EMULATOR = "$(JNEXT)" --no-sdcard --no-nextpi --no-esp --load build/loop.nex

.PHONY: all run test clean
all:
	mkdir -p build
	$(RM) build/loop.nex build/loop.map
	$(ZCC) +zxn -clib=sdcc_iy -m loop.c -o build/loop -subtype=nex -create-app -Cz--clean

run: all
	$(EMULATOR)

test: all
	$(RM) build/*.png
	$(EMULATOR) --headless --map build/loop.map --script tests/loop.jds \
		--delayed-automatic-exit-frames 980
	@set -e; for pose in idle strip hidden cabin screen reverse lap home undo; do \
		echo "Comparing $$pose.png"; \
		case "$$pose" in lap|home|undo) ref=idle ;; *) ref=$$pose ;; esac; \
		$(COMPARE) -metric AE tests/$$ref.png build/$$pose.png null:; \
		echo; \
	done

clean:
	$(RM) -r build
