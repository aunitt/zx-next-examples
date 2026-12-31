/* One screen of scattered trees followed by a repeating deep wood.
   Each art bank holds 64 columns, each 256 bytes tall. */
enum { ENTRANCE = 608, JOIN_WIDTH = 320, WOOD_WIDTH = 384,
       TREES_START = ENTRANCE + JOIN_WIDTH, ART_WIDTH = JOIN_WIDTH + WOOD_WIDTH };
