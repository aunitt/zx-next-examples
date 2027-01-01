/* Merge the water into the stereo list. On each line the DAC writes
   come first. Wait until the right margin before moving the water.
   Keep the original picture_slot indices for the forest patch. */
enum { STRIPS = 68, FIRST_WAIT = 120 - 32 - 1, WAVE_PAGE = 2*53 };
uint16_t water_slot[STRIPS];

enum { PATH_LINE = GROUND - 32, MID_LINE = 16 };
static uint16_t right_slot[PATH_HEIGHT];

static uint8_t path_colour(uint8_t row)
{
    return dusk[row < 2 ? RIM : row < 6 ? HIGHLIGHT : row < PATH_HEIGHT ? PATH : SHADE] >> 1;
}

/* The left edge stays on land. At the right edge, let the path
   taper away one row at a time, following the two sloping banks. */
static void path_border(uint16_t camera)
{
    static uint16_t previous;
    uint16_t column = camera > CLEARING ? camera - CLEARING - 1 : 0;
    if (previous == column) return;
    previous = column;
    for (uint8_t row = 0; row < PATH_HEIGHT; ++row) {
        uint8_t gap = column >= path_limits[row][0] && column <= RIGHT_ORIGIN + path_limits[row][1];
        seek_copper(right_slot[row]);
        ZXN_NEXTREGA(REG_COPPER_DATA, gap ? dusk[SHADE] >> 1 : path_colour(row));
    }
}

static void water_before(uint16_t line)
{
    static uint8_t strip;
    while (strip < STRIPS && FIRST_WAIT + 2*strip < line) {
        write_copper(CU_WAIT(FIRST_WAIT + 2*strip, 40));
        water_slot[strip++] = copper_bytes + 3;
        write_copper(CU_MOVE(REG_LAYER_2_OFFSET_X, 0));
        write_copper(CU_MOVE(LAYER_2_X_MSB, 0));
        copper_bytes += 6;
    }
}

/* The hardware wraps after 320 columns. A ripple can cross both
   column 255 and column 319 while walking, so patch both MOVEs. */
extern void write_water(const uint8_t *offsets) __z88dk_fastcall;
static void update_water(void)
{
    static uint8_t phase;
    uint8_t old = ZXN_READ_MMU2();
    static uint8_t offsets[STRIPS];
    if (world.camera > CLEARING) {
        ZXN_WRITE_MMU2(WAVE_PAGE + (phase >> 6));
        memcpy(offsets, (const uint8_t *)(MMU2_BASE + (phase & 63) * 128u), STRIPS);
        if (world.camera < LAST_CAMERA) memset(offsets, 0, 16);
        ++phase;
    } else {
        memset(offsets, 0, STRIPS);
    }
    write_water(offsets);
    ZXN_WRITE_MMU2(old);
}
