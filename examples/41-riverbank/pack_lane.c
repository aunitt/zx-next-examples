/* Run the existing path generator on the host. The Next can then
   spend the space that held the drawing routines on the river. */
#include <stdio.h>
#include <stdlib.h>
#include "../../shared/tilemap/tile_scroll.h"
#include "tree.h"
#include "../../shared/palette_index.h"
enum {
    GROUND = 192, SUN = 9, MOUNTAINS, FOOTHILLS, PINES, MEADOW,
    GRASS, SHADE, PATH, HIGHLIGHT, RIM, ART_BASE = 0x6800,
    PATTERNS = 192, CHANGE = CLEARING / CELL, SHORE = LAST_CAMERA / CELL
};
#include "../../shared/cabin.h"
#include "../../shared/tilemap/tiles.h"
#include "plant_tree.h"

static Tile original[PATTERNS], shore[PATTERNS], packed[2][PATTERNS];
static MapRow river[MAP_ROWS];

static void read_file(const char *name, void *data, size_t bytes)
{
    FILE *in = fopen(name, "rb");
    if (!in || fread(data, 1, bytes, in) != bytes || fclose(in)) abort();
}

static void save(const char *name, const void *data, size_t bytes)
{
    FILE *out = fopen(name, "wb");
    if (!out || fwrite(data, 1, bytes, out) != bytes || fclose(out)) abort();
}

/* The river uses the path's existing 16 inks. Translate each nibble. */
static void recolour(void)
{
    static const unsigned char ink[] = {0,6,4,3,5,12,13,7,8,9,10,11,14,1,8,11};
    for (int t = 0; t < PATTERNS; ++t)
        for (int j = 0; j < TILE_BYTES; ++j) {
            unsigned pair = shore[t][j];
            shore[t][j] = 16*ink[pair >> 4] + ink[pair & 15];
        }
}

/* Reserve the split tiles in both sets. Pack the common screen
   first so its IDs stay valid on the exact frame we change art. */
static int pack(int set, int start, int end, int used)
{
    for (int x = start; x < end; ++x)
        for (int y = 0; y < ROWS; ++y) {
            const uint8_t *tile = x < SHORE ? original[level[y][x]] :
                shore[river[FIRST_ROW+y][x-SHORE]];
            int id;
            for (id = 0; id < used; ++id)
                if (!memcmp(packed[set][id], tile, TILE_BYTES)) break;
            if (id == used) {
                if (used == EDGE_TILE) {
                    used += ROWS;
                    id = used;
                }
                if (used >= PATTERNS) {
                    fprintf(stderr, "Too many tiles in set %d at column %d\n", set, x);
                    exit(1);
                }
                memcpy(packed[set][used++], tile, TILE_BYTES);
            }
            level[y][x] = id;
        }
    return used;
}

/* Walk the packed path both ways. For each pixel step verify the
   entering and leaving edges against the unscrolled map, including
   the temporary 8x8 patterns at the two ends of a partial tile. */
static void check_edges(void)
{
    MapRow view[MAP_ROWS] = {{0}};
    World w = {START_FOX, 0};
    int steps = 0;
    fill_map(view);
    for (int direction = 1; direction >= -1; direction -= 2) {
        while (!blocked(w.fox, direction)) {
            if (++steps > 3 * WORLD_WIDTH) abort();
            int step = move_fox(&w, direction);
            if (sprite_x(w.fox, w.camera) < FIRST_X) abort();
            if (!step) continue;
            Tile *tiles = packed[w.camera > CLEARING];
            int scroll = w.camera % VIEW_WIDTH;
            update_edge(view, tiles, w.camera, scroll, step);
            for (int side = 0; side < VIEW_WIDTH; side += VIEW_WIDTH-1) {
                int x = w.camera + side, slot = x % VIEW_WIDTH / CELL;
                int byte = x % CELL / 2, mask = x % 2 ? 15 : 240;
                for (int y = 0; y < ROWS; ++y) {
                    int id = view[FIRST_ROW+y][slot], full = level[y][x/CELL];
                    for (int i = byte; i < TILE_BYTES; i += ROW_BYTES)
                        if ((tiles[id][i] ^ tiles[full][i]) & mask) abort();
                }
            }
        }
    }
}

int main(void)
{
    uint8_t plants[(PLANTS * PER_PLANT + TREE_TILES) * TILE_BYTES];
    read_file("build/plants.bin", plants, sizeof plants);
    read_file("build/map.bin", river, sizeof river);
    read_file("build/tiles.bin", shore, sizeof shore);
    recolour();
    load_tiles(original);
    memcpy(original[PLANT_TILE], plants, PLANTS * PER_PLANT * TILE_BYTES);
    memcpy(original[TREE_TILE], plants + PLANTS * PER_PLANT * TILE_BYTES, TREE_TILES * TILE_BYTES);
    plant_trail();
    place_landmarks(original);
    plant_tree();
    build_cabin(original);

    /* Thin out the undergrowth. Step the verge up in two stages
       so the river grass starts before the first pine. Index 123 is
       free between the last plant and the temporary edge tiles. */
    enum { LOW_GRASS = PLANT_TILE + PLANTS * PER_PLANT };
    memcpy(original[LOW_GRASS], shore[river[FOREST_ROW][0]], TILE_BYTES);
    for (int x = CHANGE; x < SHORE; ++x) {
        for (int y = 0; y < FOREST_ROW - FIRST_ROW; ++y) level[y][x] = EMPTY;
        level[FOREST_ROW - FIRST_ROW][x] = x < SHORE - 12 ? FOREST : x < SHORE - 7 ? VERGE : LOW_GRASS;
        level[FOREST_ROW - FIRST_ROW+1][x] = x < SHORE - 12 ? VERGE : FIELD;
        level[PATH_ROW - FIRST_ROW-3][x] = FIELD;
        level[PATH_ROW - FIRST_ROW-2][x] = FIELD;
        level[PATH_ROW - FIRST_ROW-1][x] = x%4 == 2 ? TUFT : FIELD;
    }
    int shared = pack(0, CHANGE, SHORE, 1);
    memcpy(packed[1], packed[0], sizeof packed[0]);
    int lane = pack(0, 0, CHANGE, shared);
    int bank = pack(1, SHORE, WORLD_COLS, shared);
    printf("Shared %d, lane %d, bank %d slots including split tiles\n", shared, lane, bank);
    save("build/lane.bin", level, sizeof level);
    save("build/path.bin", packed[0], sizeof packed[0]);
    save("build/bank.bin", packed[1], sizeof packed[1]);
    check_edges();
    return 0;
}
