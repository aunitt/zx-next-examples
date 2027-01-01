OUTPUT = build/35-tree
VIEWS = tree passed underneath jump puff empty return edge back
TEST_FRAMES = 1100
include ../../shared/undergrowth/plants.mk
LANE_FLAGS += -DAPPLE_TREE

all: tree
.PHONY: tree
tree: plants
	$(HOSTCC) -std=c99 -Wall -Wextra -Werror pack_tree.c -o build/pack_tree
	build/pack_tree >> build/plants.bin
