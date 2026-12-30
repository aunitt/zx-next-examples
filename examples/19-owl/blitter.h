/* zxnDDMA extensions on port $6b. Use the same two-clock reads and
   writes as Example 07. The 2D dimensions take the place of WR0 length. */
enum {
    RESET_DMA = 0xc3, SOURCE_HIGH = 0xd7, MODE = 0xdf,
    ROW_LENGTH = 0xe3, ROW_COUNT = 0xe7, SOURCE_STRIDE = 0xeb,
    COLOUR_KEY = 0xf3,
    PHYSICAL = 1, RECTANGLE = 2, SKIP_INK = 4, LAYER_XY = 16, SHADOW = 32,
    ART_BANK = 16, BACKUP_BANK = 20
};

static void word(uint16_t value)
{
    IO_DMA = (uint8_t)value;
    IO_DMA = value >> 8;
}

/* In 320x256 mode a DMA row runs DOWN a column. The distance between
   column starts is 48 in an owl pose, 256 in either Layer 2 picture. */
static void blit(uint32_t source, uint16_t stride, uint16_t left, uint8_t top,
                 uint16_t width, uint8_t height, uint8_t flags)
{
    IO_DMA = RESET_DMA;
    IO_DMA = SOURCE_HIGH;
    IO_DMA = source >> 16;
    IO_DMA = ROW_LENGTH;
    word(height);
    IO_DMA = ROW_COUNT;
    word(width);
    IO_DMA = SOURCE_STRIDE;
    word(stride);
    IO_DMA = COLOUR_KEY;
    IO_DMA = 0;
    IO_DMA = D_WR0_TRANSFER_A_TO_B | D_WR0_X34_A_START;
    word((uint16_t)source);
    IO_DMA = D_WR1_A_IS_MEM_INC | D_WR1_X6_A_TIMING;
    IO_DMA = D_WR1X6_A_CLEN_2;
    IO_DMA = D_WR2_B_IS_MEM_INC | D_WR2_X6_B_TIMING;
    IO_DMA = D_WR2X6_B_CLEN_2;
    IO_DMA = D_WR4 | D_WR4_CONT;
    /* The hardware sets the destination address and stride from
       Layer 2's mode, bank and coordinates. No MMU changes needed. */
    IO_DMA = MODE;
    IO_DMA = PHYSICAL | RECTANGLE | LAYER_XY | flags;
    word(left);
    IO_DMA = top;
    IO_DMA = D_LOAD;
    IO_DMA = D_ENABLE_DMA;  /* Continuous mode holds the CPU until done. */
}

/* Physical SRAM starts with 256 KiB reserved before RAM bank zero. */
#define BANK_ADDRESS(bank) (0x40000UL + (bank) * 0x4000UL)

static void save_sky(void)
{
    ZXN_WRITE_REG(REG_LAYER_2_SHADOW_RAM_BANK, BACKUP_BANK);
    blit(BANK_ADDRESS(FIRST_BANK), SCENE_HEIGHT, 0, 0, VIEW, SKY_HEIGHT, SHADOW);
}

static void restore_sky(const Flight *old)
{
    uint32_t src = BANK_ADDRESS(BACKUP_BANK) + (uint32_t)old->left * SCENE_HEIGHT + old->top;
    blit(src, SCENE_HEIGHT, old->left, old->top, old->width, HEIGHT, 0);
}

static void draw_owl(const Flight *bird)
{
    uint32_t src = BANK_ADDRESS(ART_BANK + bird->pose / PER_BANK);
    uint16_t col = (bird->pose % PER_BANK) * WIDTH + bird->skip;
    blit(src + col * HEIGHT, HEIGHT, bird->left, bird->top, bird->width, HEIGHT, SKIP_INK);
}
