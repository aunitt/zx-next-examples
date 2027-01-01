/* Each patch spans three tiles across and two down. The first three
   grow above the purple verge. The others sit beside the path. */
enum { FERN, BRAMBLE, LEAVES, CAPS, ROOT, SPROUT, PLANTS };
enum { PLANT_TILE = 87, ACROSS = 3, DOWN = 2, PER_PLANT = ACROSS * DOWN };
