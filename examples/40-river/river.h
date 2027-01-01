/* Picture coordinates include the 32 rows above raster line zero. */
enum {
    WIDTH = 320, HEIGHT = 256, CENTRE = WIDTH / 2,
    HORIZON = 120, PATH = 192, DEPTH = HEIGHT - HORIZON,
    STRIP = 2, STRIPS = DEPTH / STRIP, BIAS = 8,
    BROAD_GROUP = (STRIPS + 7) / 8,  /* round up to cover the final strip */
    SKY_INKS = 30, TILE_LIMIT = 192, TILE_BYTES = 32, MAP_BYTES = 40 * 32
};
