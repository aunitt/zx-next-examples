/* Count video frames in 08/09 and CTC ticks in 24 onwards. Zero in a period column
   means "switch that source off" in our player. A zero duration ends
   the effect. The AY keeps sounding between writes. */
typedef struct {
    uint8_t frames;
    uint16_t tone;
    uint8_t noise;
    uint8_t volume;
} Step;

enum {
    TONE_A_FINE = 0, TONE_A_COARSE = 1, NOISE_PERIOD = 6, MIXER = 7,
    VOLUME_A = 8, VOLUME_B = 9, VOLUME_C = 10,
    AY0_MONO = 0x20, AY1_MONO = 0x40, AY2_MONO = 0x80  /* NextReg $09 */
};

/* Select the register at $FFFD, then write its value at $BFFD. */
static void ay_write(uint8_t reg, uint8_t value)
{
    IO_AY_REG = reg;
    IO_AY_DAT = value;
}
