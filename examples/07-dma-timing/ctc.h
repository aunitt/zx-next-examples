/* Channel 0, timer mode, no interrupts. Divide the master clock by
   256 so even the slower exchange fits in a single 8-bit count. */
__sfr __banked __at 0x183b CTC0;
enum { CONTROL = 1, RESET_TIMER = 2, CONSTANT_FOLLOWS = 4, DIVIDE_256 = 32 };

inline void ctc_init(void)
{
    /* Two resets cover a channel still expecting a time constant. */
    CTC0 = CONTROL | RESET_TIMER;
    CTC0 = CONTROL | RESET_TIMER;
}

/* Keep these helpers inline so calls and returns don't add time
   between starting the counter and reading it. */
inline void ctc_start(void)
{
    CTC0 = CONTROL | RESET_TIMER | CONSTANT_FOLLOWS | DIVIDE_256;
    CTC0 = 0;  /* Time constant 0 means 256. Counting starts now. */
}

inline uint8_t ctc_stop(void)
{
    /* Read first, then reset. Subtracting the down-counter from zero
       gives elapsed ticks modulo 256, so the interval must fit in one period. */
    uint8_t elapsed = (uint8_t)(0 - CTC0);
    CTC0 = CONTROL | RESET_TIMER;
    return elapsed;
}
