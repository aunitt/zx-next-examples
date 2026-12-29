/* Timed zxnDMA. Port A walks through RAM, port B stays on one DAC port.
   Unlike example 07, the CPU runs between transfers (burst mode). */
enum {
    DAC_LEFT = 0x3f, DAC_CENTRE = 0xdf, DAC_RIGHT = 0x5f,
    SILENCE = 128, DMA_RESET = 0xc3,
    NORMAL = 55, HIGHER = 52, LOWER = 58  /* Nominal 875000 / 55 = 15909 samples per second. */
};

static void init_dac(void)
{
    ZXN_WRITE_REG(REG_PERIPHERAL_3, ZXN_READ_REG(REG_PERIPHERAL_3) | RP3_ENABLE_SPECDRUM);
    IO_DAC_M0 = SILENCE;  /* $DF writes to A and D together. */
    IO_DMA = DMA_RESET;
    IO_DMA = D_WR1_A_IS_MEM_INC | D_WR1_X6_A_TIMING;
    IO_DMA = D_WR1X6_A_CLEN_2;
    IO_DMA = D_WR5 | D_WR5_STOP;  /* Play once. */
}

static void play(const uint8_t *data, uint16_t length, uint8_t port, uint8_t divisor)
{
    /* Stop any previous call and centre both DACs before changing sides. */
    IO_DMA = D_DISABLE_DMA;
    IO_DAC_M0 = SILENCE;
    IO_DMA = D_WR0_TRANSFER_A_TO_B | D_WR0_X34_A_START | D_WR0_X56_LEN;
    IO_DMA = (uint8_t)(uint16_t)data;
    IO_DMA = (uint16_t)data >> 8;
    IO_DMA = (uint8_t)length;
    IO_DMA = length >> 8;
    IO_DMA = D_WR2_B_IS_IO_FIX | D_WR2_X6_B_TIMING;
    IO_DMA = D_WR2X6_B_CLEN_2 | D_WR2X6_X5_PRESCALAR;
    IO_DMA = divisor;
    IO_DMA = D_WR4 | D_WR4_BURST | D_WR4_X23_B_START;
    IO_DMA = port;
    IO_DMA = 0;
    IO_DMA = D_LOAD;
    IO_DMA = D_ENABLE_DMA;
}
