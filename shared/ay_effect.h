/* Play one row on channel A of the currently selected AY. */
static void play_step(const Step *step)
{
    /* Mixer bits are active low. Start with all six sources disabled,
       then clear bit 0 for tone A and bit 3 for noise A as needed. */
    uint8_t mixer = 0x3f;
    if (step->tone) mixer &= ~0x01;
    if (step->noise) mixer &= ~0x08;

    /* The 12-bit tone period spans two registers. A shorter period
       raises the pitch. Noise has a separate 5-bit period. */
    ay_write(TONE_A_FINE, (uint8_t)step->tone);
    ay_write(TONE_A_COARSE, step->tone >> 8);
    ay_write(NOISE_PERIOD, step->noise);
    ay_write(MIXER, mixer);
    ay_write(VOLUME_A, step->volume);  /* 0..15 keeps the envelope bit clear. */
}
