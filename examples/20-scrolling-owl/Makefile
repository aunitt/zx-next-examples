OUTPUT = build/20-flight
include ../../shared/owl/scrolling.mk

.PHONY: unit
test: unit

unit:
	mkdir -p build
	$(HOSTCC) -std=c99 -Wall -Wextra -Werror tests/wrap_test.c -o build/wrap_test
	build/wrap_test
