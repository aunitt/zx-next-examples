/* Convert Example 11's unsigned PCM at build time. Each output step
   advances 1.5 input samples. Filter out frequencies above the new
   Nyquist limit before decimating, so they don't fold into the call. */
#include <math.h>
#include <stdio.h>

enum { PAGE = 8192, INPUT_LIMIT = PAGE * 3 / 2, RADIUS = 16 };
static unsigned char source[INPUT_LIMIT];

int main(void)
{
    const double pi = acos(-1.0), cutoff = 0.30;  /* about 4.7 kHz */
    size_t length = fread(source, 1, sizeof source, stdin);
    if (!length || getchar() != EOF || ferror(stdin)) return 1;

    for (int i = 0; i < (int)length * 2 / 3; ++i) {
        double position = i * 1.5;
        double sum = 0, weight = 0;
        for (int j = (int)position - RADIUS; j <= (int)position + RADIUS; ++j) {
            double x = j - position;
            if (fabs(x) > RADIUS) continue;
            /* Hann-windowed sinc. Pad the ends with silence. */
            double sinc = x ? sin(2 * pi * cutoff * x) / (pi * x) : 2 * cutoff;
            double w = sinc * (1 + cos(pi * x / RADIUS));
            if (j >= 0 && j < (int)length) sum += (source[j] - 128) * w;
            weight += w;
        }
        long value = 128 + lround(sum / weight);
        if (value < 0 || value > 255 || putchar((int)value) == EOF) return 1;
    }
    if (fflush(stdout)) return 1;

    /* One row per gain. Scale the signed excursion from the DAC's
       silent midpoint. A whole row fits behind one high address byte. */
    FILE *volume = fopen("build/volume.bin", "wb");
    if (!volume) return 1;
    for (int gain = 0; gain <= 16; ++gain)
        for (int value = 0; value < 256; ++value) {
            int sample = (value - 128) * gain;
            if (putc(128 + (int)floor((sample + 16) / 32.0), volume) == EOF) return 1;
        }
    return fclose(volume) != 0;
}
