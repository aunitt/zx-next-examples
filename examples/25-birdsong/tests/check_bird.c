/* JNEXT 1.5.46 logs a Copper write to $2D twice, once per speaker.
   Check every scanline, including silence and the page crossing. */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

enum { SILENCE = 128, BANK_SIZE = 16384, DAC_A = 0, DAC_D = 3 };
static unsigned char pcm[BANK_SIZE];

static int check(FILE *log, unsigned length, unsigned lines)
{
    /* Raster 0 is below the upper margin in JNEXT's frame coordinates.
       At 50 Hz the line-224 wakeup falls before its frame boundary,
       at 60 Hz it falls after. These are the four D presses in bird.jds. */
    const unsigned press[] = {135, 231, 362, 377};
    const unsigned top = lines == 311 ? 64 : 40;
    const unsigned delay = lines == 311 ? 2 : 1;
    unsigned next = 0, speaker = DAC_A, previous = 0, left_cycle = 0;
    unsigned pos = length;
    char row[256];

    while (fgets(row, sizeof row, log)) {
        unsigned frame, line, cycle, chip, value, stamp;
        if (!strstr(row, ",copper,dac_mirror,")) continue;
        if (sscanf(row, "%u,%u,%*u,%*u,%u,%*[^,],copper,dac_mirror,%u,45,%x",
                   &frame, &line, &cycle, &chip, &value) != 5) return 0;
        stamp = frame * lines + line;
        if (chip != speaker || line >= lines) return 0;
        if (speaker == DAC_A) {
            if (previous && stamp != previous + 1) return 0;
            if (next < sizeof press / sizeof press[0] &&
                frame == press[next] + delay && line == top) {
                pos = 0;
                ++next;
            }
            previous = stamp;
            left_cycle = cycle;
        } else if (stamp != previous || cycle != left_cycle) return 0;

        if (value != (pos < length ? pcm[pos] : SILENCE)) {
            fprintf(stderr, "Unexpected sample at frame %u, line %u, DAC %u\n", frame, line, chip);
            return 0;
        }
        if (speaker == DAC_D) ++pos;
        speaker = speaker == DAC_A ? DAC_D : DAC_A;
    }
    return !ferror(log) && speaker == DAC_A && next == 4 && pos >= length + lines;
}

int main(int argc, char **argv)
{
    FILE *source, *log;
    unsigned length, lines;
    int ok;
    if (argc != 3) return 1;
    lines = atoi(argv[2]);
    if (lines != 311 && lines != 264) return 1;
    source = fopen("../11-dac-birdsong/reply.raw", "rb");
    if (!source) return 1;
    length = fread(pcm, 1, sizeof pcm, source);
    if (!length || fgetc(source) != EOF || ferror(source)) return 1;
    fclose(source);
    log = fopen(argv[1], "r");
    if (!log) return 1;
    ok = check(log, length, lines);
    fclose(log);
    if (!ok) {
        fprintf(stderr, "DAC check failed for %s\n", argv[1]);
        return 1;
    }
    printf("DAC passed at %u lines: both speakers, %u bytes, restart and silence\n", lines, length);
    return 0;
}
