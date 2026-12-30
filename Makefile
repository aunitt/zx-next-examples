EXAMPLES = 01-bouncing-ball 02-walking-character 03-player-movement 04-grouped-fox 05-horizontal-scrolling 06-longer-loop 07-dma-timing 08-ay-sound 09-stereo 10-ay-tune 11-dac-birdsong 12-line-interrupt 13-ctc-music 14-camera 15-tilemap 16-parallax 17-copper 18-fixed-sky 19-owl 20-scrolling-owl 21-banked-fox 22-sunset-border 23-background-music
EXAMPLE ?= 01-bouncing-ball

.PHONY: all test clean run
all test clean:
	@set -e; for example in $(EXAMPLES); do \
		$(MAKE) -C examples/$$example $@; \
	done

clean: clean-programs

run:
	$(MAKE) -C examples/$(EXAMPLE) run

# Collect the tested programs without rebuilding them. Read OUTPUT from
# each example's own Makefile so CI doesn't need a second list of filenames.
UNLISTED = $(filter-out $(addprefix examples/,$(EXAMPLES)),$(wildcard examples/[0-9][0-9]-*))

.PHONY: collect
collect: clean-programs
	@test -n "$(strip $(EXAMPLES))" || { echo "No examples listed" >&2; exit 1; }
	@test -z "$(UNLISTED)" || { echo "Missing from EXAMPLES: $(UNLISTED)" >&2; exit 1; }
	@mkdir -p build/programs
	@set -e; for example in $(EXAMPLES); do \
		$(MAKE) -C examples/$$example -f Makefile -f ../../shared/collect.mk collect-program; \
	done

.PHONY: clean-programs
clean-programs:
	$(RM) build/programs/*.nex
