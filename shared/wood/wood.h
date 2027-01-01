#include "route.h"
#include "colours.h"

/* One immutable copy of the meadow and one of the wood. Copy from
   either source into the visible ring, without disturbing the original. */
static uint8_t active_bank = FIRST_BANK;

static void copy_columns(uint16_t source, uint8_t bank, uint16_t slot, uint16_t bytes)
{
    uint8_t old2 = ZXN_READ_MMU2(), old3 = ZXN_READ_MMU3();
    ZXN_WRITE_MMU2(source / COLUMNS_PER_PAGE);
    ZXN_WRITE_MMU3(2 * bank + slot / COLUMNS_PER_PAGE);
    dma_block((uint8_t *)(MMU3_BASE + slot % COLUMNS_PER_PAGE * SCENE_HEIGHT),
              (uint8_t *)(MMU2_BASE + source % COLUMNS_PER_PAGE * SCENE_HEIGHT), bytes);
    ZXN_WRITE_MMU3(old3);
    ZXN_WRITE_MMU2(old2);
}

static void prepare_wood(void)
{
    uint16_t x;
    uint8_t old2 = ZXN_READ_MMU2(), old3 = ZXN_READ_MMU3();
    ZXN_WRITE_REG(REG_PALETTE_CONTROL, RPC_SELECT_LAYER_2_PALETTE_0);
    ZXN_WRITE_REG(REG_PALETTE_INDEX, FIRST_WOOD_INK);
    for (x = 0; x < sizeof woodland / sizeof woodland[0]; ++x) {
        ZXN_WRITE_REG(REG_PALETTE_VALUE_16, woodland[x] >> 1);
        ZXN_WRITE_REG(REG_PALETTE_VALUE_16, woodland[x] & 1);
    }

    /* The original visible picture and hidden strip are adjacent. */
    for (x = 0; x < PANORAMA_WIDTH; x += BLOCK)
        copy_columns(SCREEN_PAGE * COLUMNS_PER_PAGE + x, HILLS_PAGE / 2,
                     x, BLOCK * SCENE_HEIGHT);

    /* Leave the familiar mountains visible through holes in the
       first trees. Resolve these once, before scrolling starts. */
    for (x = 0; x < JOIN_WIDTH; x += BLOCK) {
        uint16_t hill_x = (ENTRANCE + x) % PANORAMA_WIDTH;
        uint8_t *wood = (uint8_t *)(MMU2_BASE + x % COLUMNS_PER_PAGE * SCENE_HEIGHT);
        uint8_t *hill = (uint8_t *)(MMU3_BASE + hill_x % COLUMNS_PER_PAGE * SCENE_HEIGHT);
        ZXN_WRITE_MMU2(WOOD_PAGE + x / COLUMNS_PER_PAGE);
        ZXN_WRITE_MMU3(HILLS_PAGE + hill_x / COLUMNS_PER_PAGE);
        for (uint16_t i = 0; i < BLOCK * SCENE_HEIGHT; ++i)
            if (wood[i] == SHOW_HILLS) wood[i] = hill[i];
    }
    ZXN_WRITE_MMU3(old3);
    ZXN_WRITE_MMU2(old2);
}

#ifdef RIVERBANK
/* Wait until the reflection, including its last column, has been
   shown before reusing the edge of the ring. */
static uint16_t source, target;
static void finish_scroll(void)
{
    if (source) copy_columns(source, active_bank, target, SCENE_HEIGHT);
    set_scroll();  /* Clear the last ripple even when standing still. */
}
#endif

static void follow_lane(int8_t step)
{
#ifdef RIVERBANK
    uint16_t left = landscape_x(world.camera);
    uint8_t fast = step > 0 ? world.camera > CLEARING : world.camera >= CLEARING;
    source = 0;
    if (advance_layers(&view, step, fast)) {
        source = source_column(entering_column(left, step));
        target = edge_slot(&scroll_x, step);
    }
#else
    uint16_t left = world.camera / 2;
    /* Reuse the half-speed timing from Example 16. The source
       now depends on absolute position, even when we retrace a step. */
    if (!advance_layers(&view, step, 0)) return;
    copy_columns(source_column(entering_column(left, step)), active_bank,
                 edge_slot(&scroll_x, step), SCENE_HEIGHT);
    set_scroll();
#endif
}

/* 1..5 are on the same active-low keyboard row. Caps+5 is cursor
   left. Only a fresh press starts a trip, even if held for a second. */
enum { WALKING, LOADING, ARRIVING };
static uint8_t destination, blocks_left;

static uint8_t travel(void)
{
    static uint8_t held;
    uint8_t keys = ~z80_inp(0xf7fe) & 31;
    uint8_t fresh = keys & ~held;
    held = keys;
    if (fresh && !blocks_left && !in_key_pressed(IN_KEY_SCANCODE_CAPS)) {
        destination = 0;
        while (!(fresh & 1)) {
            ++destination;
            fresh >>= 1;
        }
        blocks_left = VIEW_WIDTH / BLOCK;
    }
    if (!blocks_left) return WALKING;

    /* Prepare a second screen over ten frames. Neither the music nor
       the Copper sample stream needs to stop while we change places. */
    for (uint8_t i = 0; i < 2; ++i) {
        uint16_t slot = (VIEW_WIDTH / BLOCK - blocks_left) * BLOCK;
#ifdef RIVERBANK
        uint16_t x = landscape_x(stops_along_lane[destination].camera) + slot;
#else
        uint16_t x = stops_along_lane[destination].camera / 2 + slot;
#endif
        copy_columns(source_column(x), active_bank == FIRST_BANK ? SPARE_BANK : FIRST_BANK,
                     slot, BLOCK * SCENE_HEIGHT);
        --blocks_left;
    }
    return blocks_left ? LOADING : ARRIVING;
}

static void arrive(void)
{
    world = stops_along_lane[destination];
    active_bank = active_bank == FIRST_BANK ? SPARE_BANK : FIRST_BANK;
    ZXN_WRITE_REG(REG_LAYER_2_RAM_BANK, active_bank);
    scroll_x = view.tile_x = view.sky_twice = 0;
    set_scroll();
    motion.velocity = motion.fraction = 0;
    jump.height = jump.speed = 0;
    animate_fox(0);
}

static void refill_map(void)
{
    uint8_t previous = ZXN_READ_MMU2(), y;
    ZXN_WRITE_MMU2(LANE_PAGE);
    for (y = 0; y < ROWS; ++y)
        memcpy(map[FIRST_ROW + y], &level[y][world.camera / CELL], MAP_COLS);
    ZXN_WRITE_MMU2(previous);
}
