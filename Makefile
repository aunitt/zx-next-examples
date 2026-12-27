.PHONY: all test clean run
all test clean run:
	$(MAKE) -C examples/01-bouncing-ball $@
