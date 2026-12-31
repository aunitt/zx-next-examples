/* The two DMA ports are the ends of a transfer. Configure both for
   incrementing RAM addresses and two clocks per read or write. */
static void configure_dma(void)
{
    const uint8_t reset_dma = 0xc3;
    IO_DMA = reset_dma;
    IO_DMA = D_WR1_A_IS_MEM_INC | D_WR1_X6_A_TIMING;
    IO_DMA = D_WR1X6_A_CLEN_2;
    IO_DMA = D_WR2_B_IS_MEM_INC | D_WR2_X6_B_TIMING;
    IO_DMA = D_WR2X6_B_CLEN_2;
    IO_DMA = D_WR5 | D_WR5_STOP;  /* No automatic restart. */
}

/* Like memcpy, destination first. The hardware expects the source
   (port A), length and destination (port B), each low byte first. */
#ifdef WOODLAND
#define dma_copy(dst, src) dma_block(dst, src, SCENE_HEIGHT)
static void dma_block(uint8_t *dest, const uint8_t *src, uint16_t length)
{
#else
static void dma_copy(uint8_t *dest, const uint8_t *src)
{
    enum { length = SCENE_HEIGHT };
#endif
    IO_DMA = D_WR0_TRANSFER_A_TO_B | D_WR0_X34_A_START | D_WR0_X56_LEN;
    IO_DMA = (uint8_t)(uint16_t)src;
    IO_DMA = (uint16_t)src >> 8;
    IO_DMA = (uint8_t)length;
    IO_DMA = length >> 8;
    IO_DMA = D_WR4 | D_WR4_CONT | D_WR4_X23_B_START;
    IO_DMA = (uint8_t)(uint16_t)dest;
    IO_DMA = (uint16_t)dest >> 8;
    IO_DMA = D_LOAD;
    IO_DMA = D_ENABLE_DMA;
    /* In continuous mode the CPU waits until the transfer finishes.
       It is safe to reuse the buffer or restore the MMU on return. */
}

uint8_t use_dma = 0;

/* The world consists of 320 visible columns followed by 80 hidden ones.
   Each part has its own first column and wraps at its own width. */
uint16_t scroll_x = 0;
uint8_t strip_x = 0;

static void set_scroll(void)
{
    /* Only the visible part has a hardware offset, just like example 05. */
    ZXN_WRITE_REG(REG_LAYER_2_OFFSET_X, (uint8_t)scroll_x);
    ZXN_WRITE_REG(LAYER_2_X_MSB, scroll_x >> 8);
}

static void exchange_columns(void)
{
    static uint8_t saved[SCENE_HEIGHT];
    uint8_t old_screen = ZXN_READ_MMU2();
    uint8_t old_strip = ZXN_READ_MMU3();
    uint8_t *screen = (uint8_t *)(MMU2_BASE + (scroll_x % COLUMNS_PER_PAGE) * SCENE_HEIGHT);
    uint8_t *strip = (uint8_t *)(MMU3_BASE + (strip_x % COLUMNS_PER_PAGE) * SCENE_HEIGHT);

    /* Map one page from each part. In this mode a column is 256 consecutive
       bytes, so we can exchange two columns with three short copies. */
    ZXN_WRITE_MMU2(SCREEN_PAGE + scroll_x / COLUMNS_PER_PAGE);
    ZXN_WRITE_MMU3(STRIP_PAGE + strip_x / COLUMNS_PER_PAGE);
    if (use_dma) {
        dma_copy(saved, screen);
        dma_copy(screen, strip);
        dma_copy(strip, saved);
    } else {
        memcpy(saved, screen, SCENE_HEIGHT);
        memcpy(screen, strip, SCENE_HEIGHT);
        memcpy(strip, saved, SCENE_HEIGHT);
    }
    ZXN_WRITE_MMU3(old_strip);
    ZXN_WRITE_MMU2(old_screen);
}

/* The old left edge becomes the new right edge. Undo the operations
   in reverse order on the way back. Example 07 times the exchange,
   while 14 can pass exchange_columns directly. */
static void scroll_by(int8_t step, void (*swap)(void))
{
    if (step > 0) {
        swap();
        if (++scroll_x == SCENE_WIDTH) scroll_x = 0;
        if (++strip_x == STRIP_WIDTH) strip_x = 0;
    } else if (step < 0) {
        if (scroll_x == 0) scroll_x = SCENE_WIDTH;
        if (strip_x == 0) strip_x = STRIP_WIDTH;
        --scroll_x;
        --strip_x;
        swap();
    } else {
        return;
    }
    set_scroll();
}
