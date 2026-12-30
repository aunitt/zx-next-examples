/* Example 11's short reply lives in bank 19, between the fox drawings
   and the shadow picture. Only MMU 1 ($2000-$3fff) is needed to read it. */
enum {
    BIRD_PAGE = 2 * 19, PAGE_BYTES = 8192, WINDOW = 0x2000,
    SILENT = 128, SAMPLE_X = 8, SPLIT_LINE = 80,
    MAX_LINES = 320, MAX_PICTURE_WORDS = 192
};
extern const uint16_t bird_length;

/* The Copper has room for 1024 words. Budget two per scanline for
   sound, plus the 162 graphics words (including the final stop). */
static uint16_t sound_slot[MAX_LINES];
static uint16_t picture_slot[MAX_PICTURE_WORDS];
static uint16_t lines, played;
static uint16_t copper_bytes, picture_word;
static uint8_t patching;

static void init_bird(uint16_t height)
{
    lines = height;
    played = bird_length + lines;  /* All slots already contain silence. */
    ZXN_WRITE_REG(REG_PERIPHERAL_3, ZXN_READ_REG(REG_PERIPHERAL_3) | RP3_ENABLE_SPECDRUM);
    IO_DAC_M0 = SILENT;
}

/* Keep the same run mode when changing the high address bits. That
   moves the CPU's write pointer without restarting the Copper. */
static void seek_copper(uint16_t address)
{
    ZXN_NEXTREGA(REG_COPPER_CONTROL_H, RCCH_COPPER_RUN_VBI | (address >> 8));
    ZXN_NEXTREGA(REG_COPPER_CONTROL_L, (uint8_t)address);
}

/* During setup, merge one DAC write per line with the original sunset.
   CU_WAIT stores the low eight line bits in the second byte and the
   ninth in bit 0 of the first byte. Bit 7 distinguishes WAIT from MOVE. */
static void emit(uint16_t instruction)
{
    static uint16_t added;

    if (picture_word >= MAX_PICTURE_WORDS) {
        puts("Too many Copper graphics words");
        for (;;) {}
    }
    if (patching) {
        /* The forest patch spans several WAITs, so its eight words
           are no longer adjacent. Leave their interleaved samples alone. */
        seek_copper(picture_slot[picture_word++]);
    } else {
        if (instruction & 0x80) {
            uint16_t line = (instruction >> 8) | ((instruction & 1) << 8);
            if (instruction == CU_STOP) line = lines - 1;
            if (line >= MAX_LINES) {
                puts("Unsupported Copper frame height");
                for (;;) {}
            }
            while (added <= line) {
                /* Sound at X=8 precedes any colour changes at X=40.
                   Byte 3 of the WAIT/MOVE pair holds just the level. */
                write_copper(CU_WAIT(added, SAMPLE_X));
                sound_slot[added++] = copper_bytes + 3;
                write_copper(CU_MOVE(REG_DAC_MONO, SILENT));
                copper_bytes += 4;
            }
        }
        picture_slot[picture_word++] = copper_bytes;
        copper_bytes += 2;
    }
    write_copper(instruction);
}

static void patch_forest(uint16_t original_address)
{
    patching = 1;
    picture_word = original_address / 2;
}

/* Keep writing 128 for one full frame after the last sample. Otherwise
   the Copper will repeat the tail every time its program restarts. */
static void fill_samples(uint16_t first, uint16_t end)
{
    uint8_t old_page;
    uint16_t i;
    if (played >= bird_length + lines) return;

    old_page = ZXN_READ_MMU1();
    ZXN_WRITE_MMU1(played < PAGE_BYTES ? BIRD_PAGE : BIRD_PAGE + 1);
    for (i = first; i < end; ++i) {
        uint8_t value = SILENT;
        if (played < bird_length) {
            if (played == PAGE_BYTES) ZXN_WRITE_MMU1(BIRD_PAGE + 1);
            value = *(const uint8_t *)(WINDOW + (played % PAGE_BYTES));
        }
        ++played;
        seek_copper(sound_slot[i]);
        ZXN_NEXTREGA(REG_COPPER_DATA, value);
    }
    ZXN_WRITE_MMU1(old_page);
}

/* After line 224 the Copper is still playing the end of the previous
   frame. Only replace the first part, which it has already passed. */
static void start_bird_frame(void)
{
    static uint8_t held;
    uint8_t down = in_key_pressed(IN_KEY_SCANCODE_d) != 0;
    if (down && !held) played = 0;
    held = down;
    fill_samples(0, SPLIT_LINE);
}

/* Once the beam wraps, the old tail is safe to replace. */
static void finish_bird_frame(void)
{
    fill_samples(SPLIT_LINE, lines);
}
