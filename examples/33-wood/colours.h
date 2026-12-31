/* The first twenty Layer 2 inks already belong to the sunset.
   Each octal digit gives one three-bit channel, in RGB order. */
enum {
    FIRST_WOOD_INK = 20, NIGHT_LEAF = FIRST_WOOD_INK, LEAF, MOSS, SAGE,
    BARK, GROOVE, LIT_BARK, TWIG, VIOLET, HEATHER, MAUVE, ROSE,
    PEACH, AMBER, HONEY, FIREFLY, SHOW_HILLS = 255
};
static const uint16_t woodland[] = {
    0012, 0123, 0234, 0344,
    0112, 0223, 0434, 0545, 0224, 0335, 0546, 0656,
    0765, 0753, 0764, 0776
};
