EXAMPLES = 01-bouncing-ball 02-walking-character 03-player-movement 04-grouped-fox 05-horizontal-scrolling 06-longer-loop
EXAMPLE ?= 01-bouncing-ball

.PHONY: all test clean run
all test clean:
	@set -e; for example in $(EXAMPLES); do \
		$(MAKE) -C examples/$$example $@; \
	done

run:
	$(MAKE) -C examples/$(EXAMPLE) run
