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
static void dma_copy(uint8_t *dest, const uint8_t *src)
{
    IO_DMA = D_WR0_TRANSFER_A_TO_B | D_WR0_X34_A_START | D_WR0_X56_LEN;
    IO_DMA = (uint8_t)(uint16_t)src;
    IO_DMA = (uint16_t)src >> 8;
    IO_DMA = (uint8_t)SCENE_HEIGHT;
    IO_DMA = SCENE_HEIGHT >> 8;
    IO_DMA = D_WR4 | D_WR4_CONT | D_WR4_X23_B_START;
    IO_DMA = (uint8_t)(uint16_t)dest;
    IO_DMA = (uint16_t)dest >> 8;
    IO_DMA = D_LOAD;
    IO_DMA = D_ENABLE_DMA;
    /* In continuous mode the CPU waits until the transfer finishes.
       It is safe to reuse the buffer or restore the MMU on return. */
}
