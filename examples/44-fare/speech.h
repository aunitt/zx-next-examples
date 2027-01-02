#include "fare.h"

/* The panels end at slot 44. Block 63 is their background. */
enum {
    MOUTH_BLOCK = FERRY_BLOCK + FERRY_BLOCKS,
    BUBBLE_BLOCK = MOUTH_BLOCK + 1, BUBBLE_SLOT = 45,
    BUBBLE_X = 12, BUBBLE_Y = 119
};
#define BUBBLE_BASE 0x80u  /* Palette group 8. */
extern const uint8_t speech_pixels[];
static Conversation conversation;

static void bubble_anchor(uint8_t visible)
{
    IO_SPRITE_SLOT = BUBBLE_SLOT;
    IO_SPRITE_ATTRIBUTE = BUBBLE_X;
    IO_SPRITE_ATTRIBUTE = BUBBLE_Y;
    IO_SPRITE_ATTRIBUTE = BUBBLE_BASE;
    IO_SPRITE_ATTRIBUTE = visible | EXTENDED | BUBBLE_BLOCK;
    IO_SPRITE_ATTRIBUTE = FOUR_BIT | UNIFIED;
}

static void load_speech(void)
{
    static const uint8_t trim[] = {0x21, 0x49, 0xfa, 0xff};
    const uint8_t *pixel = speech_pixels;
    uint8_t old2 = ZXN_READ_MMU2(), old3 = ZXN_READ_MMU3();
    ZXN_WRITE_MMU2(BANK_PAGE);
    ZXN_WRITE_MMU3(BANK_PAGE + 1);
    IO_SPRITE_SLOT = MOUTH_BLOCK;
    for (uint8_t i = 0; i < 128; ++i) IO_SPRITE_PATTERN = *pixel++;
    for (uint8_t i = 0; i < BUBBLE_COLS * BUBBLE_ROWS / 2; ++i) {
        IO_SPRITE_SLOT = BUBBLE_BLOCK + i;
        for (uint16_t n = 0; n < 256; ++n) IO_SPRITE_PATTERN = *pixel++;
    }
    ZXN_WRITE_MMU3(old3);
    ZXN_WRITE_MMU2(old2);

    ZXN_WRITE_REG(REG_PALETTE_CONTROL, RPC_SELECT_SPRITES_PALETTE_0);
    ZXN_WRITE_REG(REG_PALETTE_INDEX, (uint8_t)(BUBBLE_BASE + 1));
    for (uint8_t i = 0; i < sizeof trim; ++i)
        ZXN_WRITE_REG(REG_PALETTE_VALUE_8, trim[i]);

    bubble_anchor(0);
    for (uint8_t i = 1; i < BUBBLE_COLS * BUBBLE_ROWS; ++i) {
        IO_SPRITE_SLOT = BUBBLE_SLOT + i;
        IO_SPRITE_ATTRIBUTE = (i % (unsigned)BUBBLE_COLS) * TILE;
        IO_SPRITE_ATTRIBUTE = i < BUBBLE_COLS ? 0 : TILE;
        IO_SPRITE_ATTRIBUTE = BUBBLE_BASE;
        IO_SPRITE_ATTRIBUTE = VISIBLE | EXTENDED | (BUBBLE_BLOCK + (i >> 1));
        IO_SPRITE_ATTRIBUTE = RELATIVE | ((i & 1) ? SECOND_HALF : 0);
    }
}

/* Square 3 holds the mouth just below the eye. Its usual picture
   is number 4 because the eye has an extra picture for blinking. */
static void move_mouth(uint8_t open)
{
    IO_SPRITE_SLOT = FERRY_SLOT + 3;
    IO_SPRITE_ATTRIBUTE = 0;
    IO_SPRITE_ATTRIBUTE = TILE;
    IO_SPRITE_ATTRIBUTE = FERRY_PALETTE << 4;
    IO_SPRITE_ATTRIBUTE = VISIBLE | EXTENDED | (open ? MOUTH_BLOCK : FERRY_BLOCK + 2);
    IO_SPRITE_ATTRIBUTE = RELATIVE;
}

static void show_speech(void)
{
    static uint8_t shown, talking;
    if (world.fox != LAST_X && !conversation.message) return;
    uint8_t message = converse(&conversation, world.fox == LAST_X, jump.height != 0, meadow.count);
    uint8_t open = message && mouth_open(conversation.age);
    if (open != talking) {
        move_mouth(open);
        talking = open;
    }
    if (message == shown) return;
    shown = message;
    if (message) {
        /* Entries 8 to 15 are the eight possible overlaps of three
           messages. Reveal one by changing just these eight colours. */
        ZXN_WRITE_REG(REG_PALETTE_CONTROL, RPC_SELECT_SPRITES_PALETTE_0);
        ZXN_WRITE_REG(REG_PALETTE_INDEX, (uint8_t)(BUBBLE_BASE + 8));
        for (uint8_t mask = 0; mask < 8; ++mask)
            ZXN_WRITE_REG(REG_PALETTE_VALUE_8, (mask & message) ? 0x21 : 0xff);
        ZXN_WRITE_REG(REG_PALETTE_CONTROL, RPC_SELECT_TILEMAP_PALETTE_1);
    }
    bubble_anchor(message ? VISIBLE : 0);
}
