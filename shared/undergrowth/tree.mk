include ../../shared/undergrowth/plants.mk
LANE_FLAGS += -DAPPLE_TREE

all: tree
.PHONY: tree
tree: plants
	$(HOSTCC) -std=c99 -Wall -Wextra -Werror -I. $(LANE_FLAGS) $(PLANTS)/pack_tree.c -o build/pack_tree
	build/pack_tree >> build/plants.bin
