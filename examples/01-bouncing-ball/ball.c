#include <arch/zxn.h>
#include <stdint.h>
#include <intrinsic.h>

enum { SIZE = 16, RIGHT = 320 - SIZE, BOTTOM = 256 - SIZE };

/* Sprite palette entries 1 to 8, dark to light, in RRRGGGBB format. */
static const uint8_t colours[] = {
    0x26, 0x2b, 0x13, 0x17, 0x1b, 0x3f, 0x9f, 0xff
};

/* Each digit is a palette index. Zero is transparent. */
static const char ball[SIZE][SIZE + 1] = {
    "0000012332100000",
    "0001345665431000",
    "0013567776653100",
    "0135788766665310",
    "0357887655555430",
    "1457876555555431",
    "2567765555554432",
    "3566655555544432",
    "3555555555444332",
    "2455555544443321",
    "1344444443333221",
    "0234444333332120",
    "0123333332221210",
    "0012222221122100",
    "0001111122221000",
    "0000012221100000"
};

/* The emulator tests read these symbols from the linker map. */
uint16_t x = 224, y = 192;
int8_t dx = 2, dy = 2;
volatile uint16_t frame;

static void load_ball(void)
{
    uint16_t row, col;
    ZXN_WRITE_REG(REG_PALETTE_CONTROL, RPC_SELECT_SPRITES_PALETTE_0);
    ZXN_WRITE_REG(REG_PALETTE_INDEX, 1);
    for (col = 0; col < sizeof colours; ++col)
        ZXN_WRITE_REG(REG_PALETTE_VALUE_8, colours[col]);
    ZXN_WRITE_REG(REG_SPRITE_TRANSPARENCY_INDEX, 0);

    IO_SPRITE_SLOT = 0;
    for (row = 0; row < SIZE; ++row)
        for (col = 0; col < SIZE; ++col)
            IO_SPRITE_PATTERN = ball[row][col] - '0';
}

static void show_ball(void)
{
    IO_SPRITE_SLOT = 0;
    IO_SPRITE_ATTRIBUTE = (uint8_t)x;
    IO_SPRITE_ATTRIBUTE = (uint8_t)y;
    IO_SPRITE_ATTRIBUTE = x >> 8;  /* Bit 8 lets X go past 255. */
    IO_SPRITE_ATTRIBUTE = 0x80;    /* Visible, four attributes, pattern 0. */
}

static void wait_for_frame(void)
{
    /* The 192 picture lines and 32 lower border lines end just before
       line 224. If we're still on 224, wait for it to pass first so
       we can't count the same frame twice. */
    IO_NEXTREG_REG = REG_ACTIVE_VIDEO_LINE_L;
    while (IO_NEXTREG_DAT == 224) {}
    while (IO_NEXTREG_DAT != 224) {}
}

int main(void)
{
    /* z88dk emits the Z80 DI instruction to disable maskable interrupts.
       The display keeps running, so wait_for_frame() can read the current
       scanline to time the animation without an interrupt handler. */
    intrinsic_di();
    zx_border(INK_BLACK);
    zx_cls(PAPER_BLACK);
    load_ball();
    show_ball();
    ZXN_WRITE_REG(REG_SPRITE_LAYER_SYSTEM,
                  RSLS_SPRITES_VISIBLE | RSLS_SPRITES_OVER_BORDER);

    for (;;) {
        wait_for_frame();
        x += dx;
        y += dy;
        if (x == 0 || x == RIGHT) dx = -dx;
        if (y == 0 || y == BOTTOM) dy = -dy;
        show_ball();
        ++frame;
    }
}
