/* CTC 0 runs as a timer. Its output pulses feed CTC 1 as a counter.
   At a nominal 28 MHz, 28,000,000 / 16 / 175 / 200 = 50 Hz. */
__sfr __banked __at 0x183b CTC0;
__sfr __banked __at 0x193b CTC1;

enum {
    CONTROL = 1, RESET_TIMER = 2, CONSTANT_FOLLOWS = 4,
    COUNTER_MODE = 64, INTERRUPT_ON_ZERO = 128,
    CTC1_VECTOR = 8  /* Hardware IM 2, prefix zero. CTC 0 is 6. */
};

static void start_music_clock(void)
{
    /* Reset twice in case the first byte is taken as a time constant. */
    CTC0 = CONTROL | RESET_TIMER;
    CTC0 = CONTROL | RESET_TIMER;
    CTC1 = CONTROL | RESET_TIMER;
    CTC1 = CONTROL | RESET_TIMER;

    ZXN_WRITE_REG(REG_INTERRUPT_STATUS_1, RI1_CTC_CHANNEL_1);
    ZXN_WRITE_REG(REG_INTERRUPT_ENABLE_1, RI1_CTC_CHANNEL_1);

    /* Arm the counter before starting the timer. Bit 5 clear selects
       the timer's divide-by-16 prescaler. Only CTC 1 interrupts. */
    CTC1 = CONTROL | RESET_TIMER | CONSTANT_FOLLOWS | COUNTER_MODE | INTERRUPT_ON_ZERO;
    CTC1 = 200;
    CTC0 = CONTROL | RESET_TIMER | CONSTANT_FOLLOWS;
    CTC0 = 175;
}
