/* Check the actual Copper writes, including the two speakers, every
   sample in both directions and all silence between phrases. */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "perch.h"

static unsigned char pcm[7636];

static int expected(int frame, int rate, int pair, int left)
{
    /* The same walk at either refresh rate, one pixel per frame.
       Each pass starts 96 pixels away. The middle and last calls
       start after another 76 and 156 pixels respectively. */
    int returning = frame >= 627;
    int step = frame - (returning ? 627 : 330);
    int start = 0, end = sizeof pcm;
    Gains gain;
    if (frame >= (rate == 50 ? 842 : 841)) {
        step = frame - (rate == 50 ? 842 : 841);
        gain = pan(0);
    } else {
        if (step < 0 || step > 200) return 128;
        gain = pan(returning ? 96 - step : step - 96);
        if (step >= 156) {
            start = PAUSE;
            step -= 156;
        } else if (step >= 76) {
            step -= 76;
        } else {
            end = PAUSE;
        }
    }
    int pos = start + step * (rate == 50 ? 207 : 176) + pair;
    if (pos >= end) return 128;
    int amplitude = (pcm[pos] - 128) * (left ? gain.left : gain.right);
    /* Bias by 128 * 32 before rounding, including negative samples. */
    return (128 * 32 + amplitude + 16) / 32;
}

static int check(FILE *log, int rate)
{
    int height = rate == 50 ? 311 : 264;
    int top = rate == 50 ? 64 : 40;
    int pairs = rate == 50 ? 207 : 176;
    int raster = 300, pair = 0, left = 1;
    char row[256];

    while (fgets(row, sizeof row, log)) {
        int frame, line, dac, reg;
        unsigned value;
        if (!strstr(row, ",copper,dac_mirror,")) continue;
        if (sscanf(row, "%d,%d,%*u,%*u,%*u,%*[^,],copper,dac_mirror,%d,%d,%x",
                   &frame, &line, &dac, &reg, &value) != 5) return 0;

        /* Raster line zero comes after JNEXT's top margin. */
        frame -= line < top;
        if (frame < 300) continue;
        line = (line + height - top) % height;
        int want = expected(raster, rate, pair, left);
        if (frame != raster || line != pair * 3 / 2 ||
            dac != (left ? 1 : 2) || reg != (left ? 44 : 46) || (int)value != want) {
            fprintf(stderr, "%d Hz frame %d pair %d expected %s %d, got frame %d line %d DAC %d value %u\n",
                    rate, raster, pair, left ? "left" : "right", want, frame, line, dac, value);
            return 0;
        }
        left = !left;
        if (left && ++pair == pairs) {
            pair = 0;
            ++raster;
        }
    }
    return !ferror(log) && raster >= 910;
}

int main(int argc, char **argv)
{
    if (argc != 3 || fread(pcm, 1, sizeof pcm, stdin) != sizeof pcm ||
        getchar() != EOF || ferror(stdin)) return 1;
    for (int i = 1; i <= 2; ++i) {
        FILE *log = fopen(argv[i], "r");
        if (!log || !check(log, i == 1 ? 50 : 60)) return 1;
        fclose(log);
    }
    puts("Stereo DAC passed at 50 and 60 Hz, both walks and centred playback");
    return 0;
}
