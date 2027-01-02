EXAMPLES = 01-bouncing-ball 02-walking-character 03-player-movement 04-grouped-fox 05-horizontal-scrolling 06-longer-loop 07-dma-timing 08-ay-sound 09-stereo 10-ay-tune 11-dac-birdsong 12-line-interrupt 13-ctc-music 14-camera 15-tilemap 16-parallax 17-copper 18-fixed-sky 19-owl 20-scrolling-owl 21-banked-fox 22-sunset-border 23-background-music 24-ay-chime 25-birdsong 26-apple 27-footsteps 28-acceleration 29-jump 30-four-bit 31-meadow 32-lane 33-wood 34-undergrowth 35-apple-tree 36-canopy 37-log 38-artwork 39-bird 40-river 41-riverbank 42-wide-river 43-badger 44-fare
EXAMPLE ?= 01-bouncing-ball

# CI runs thirteen slices of the same list. Keep the last slice open
# so new examples join the tests without another workflow change.
# Only test is scoped. collect always checks the complete list.
ifdef TEST_GROUP
GROUP_basics := $(wordlist 1,13,$(EXAMPLES))
GROUP_scenery := $(wordlist 14,20,$(EXAMPLES))
GROUP_integration := $(wordlist 21,23,$(EXAMPLES))
GROUP_effects := $(wordlist 24,25,$(EXAMPLES))
GROUP_game := $(wordlist 26,28,$(EXAMPLES))
GROUP_movement := $(wordlist 29,31,$(EXAMPLES))
GROUP_lane := $(word 32,$(EXAMPLES))
GROUP_woodland := $(word 33,$(EXAMPLES))
GROUP_undergrowth := $(word 34,$(EXAMPLES))
GROUP_trees := $(wordlist 35,36,$(EXAMPLES))
GROUP_obstacles := $(wordlist 37,40,$(EXAMPLES))
GROUP_river := $(wordlist 41,43,$(EXAMPLES))
GROUP_ferry := $(wordlist 44,$(words $(EXAMPLES)),$(EXAMPLES))
test: EXAMPLES := $(GROUP_$(TEST_GROUP))
endif

.PHONY: all test clean run
all test clean:
	@test -n "$(strip $(EXAMPLES))" || { echo "No examples selected for $@"; exit 1; }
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
