/* Two small input indicators. A held key sinks two pixels and lights up.
   Both can light up even though the two directions cancel each other. */
enum { O_PATTERN = FOX_PATTERNS, P_PATTERN };

static const char keycaps[2][257] = {
    "0000000000000000"
    "0000000777777770"
    "0000007111111117"
    "0000007111111117"
    "0000007115551117"
    "0004007151115117"
    "0044007151115117"
    "0444407151115117"
    "0044007151115117"
    "0004007151115117"
    "0000007115551117"
    "0000007111111117"
    "0000007111111117"
    "0000000777777770"
    "0000000666666660"
    "0000000000000000",

    "0000000000000000"
    "0777777770000000"
    "7111111117000000"
    "7111111117000000"
    "7115555117000000"
    "7115111517004000"
    "7115111517004400"
    "7115555117044440"
    "7115111117004400"
    "7115111117004000"
    "7115111117000000"
    "7111111117000000"
    "7111111117000000"
    "0777777770000000"
    "0666666660000000"
    "0000000000000000"
};

static void load_keycaps(void)
{
    /* The normal keys use the fox colours. Offset 1 selects entries 16-31
       for the gold pressed keys. Only the first eight entries are used. */
    static const uint8_t lit[] = { 0, 0xf8, 0, 0, 0xfe, 0x21, 0xa4, 0xf0 };
    uint8_t i;
    ZXN_WRITE_REG(REG_PALETTE_CONTROL, RPC_SELECT_SPRITES_PALETTE_0);
    ZXN_WRITE_REG(REG_PALETTE_INDEX, 16);
    for (i = 0; i < sizeof lit; ++i)
        ZXN_WRITE_REG(REG_PALETTE_VALUE_8, lit[i]);

    load_pattern(O_PATTERN, keycaps[0]);
    load_pattern(P_PATTERN, keycaps[1]);
}

static void keycap(uint8_t slot, uint8_t left, uint8_t pattern, uint8_t held)
{
    IO_SPRITE_SLOT = slot;
    IO_SPRITE_ATTRIBUTE = left;
    IO_SPRITE_ATTRIBUTE = held ? 219 : 217;
    IO_SPRITE_ATTRIBUTE = held ? 0x10 : 0;
    IO_SPRITE_ATTRIBUTE = VISIBLE | EXTENDED | pattern;
    IO_SPRITE_ATTRIBUTE = SCALE_2X;
}

static void show_keycaps(uint8_t first_slot, uint8_t left, uint8_t right)
{
    keycap(first_slot, 124, O_PATTERN, left);
    keycap(first_slot + 1, 164, P_PATTERN, right);
}
