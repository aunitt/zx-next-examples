/* Check JNEXT's DMA writes against the actual PCM files. The $DF port
   produces two log entries at the same cycle, one per speaker. */
#include <stdio.h>
#include <string.h>

enum { LEFT = 0x3f, CENTRE = 0xdf, RIGHT = 0x5f, DAC_A = 0, DAC_D = 3 };

static int next_write(FILE *log, unsigned port, unsigned dac, int value,
                      unsigned *cycle)
{
    char row[256];
    while (fgets(row, sizeof row, log)) {
        unsigned target, byte, address;
        if (!strstr(row, ",dma,dac,")) continue;
        /* Columns 5, 9, 11 and 15 of --audio-log in JNEXT 1.5.46. */
        return sscanf(row, "%*u,%*u,%*u,%*u,%u,%*[^,],dma,dac,%u,%*u,%x,%*[^,],%*u,%*[^,],%x",
                      cycle, &target, &byte, &address) == 4 &&
               address == port && target == dac && byte == (unsigned)value;
    }
    return 0;
}

static int check_call(FILE *log, unsigned port, unsigned divisor)
{
    const char *path = port == RIGHT ? "reply.raw" : "call.raw";
    FILE *pcm = fopen(path, "rb");
    unsigned cycle, other, previous = 0, count = 0;
    int value, ok = 1;
    if (!pcm) {
        perror(path);
        return 0;
    }
    while ((value = fgetc(pcm)) != EOF) {
        unsigned dac = port == RIGHT ? DAC_D : DAC_A;
        if (!next_write(log, port, dac, value, &cycle) ||
            (port == CENTRE && (!next_write(log, port, DAC_D, value, &other) ||
                                other != cycle))) {
            fprintf(stderr, "%s byte %u did not reach port $%02X as expected\n",
                    path, count, port);
            ok = 0;
            break;
        }
        /* One prescaler unit is 32 master clocks. Allow the CPU to finish
           its current instruction before the DMA gets the bus. */
        if (count && (cycle - previous < 32 * divisor ||
                      cycle - previous > 32 * divisor + 64)) {
            fprintf(stderr, "Unexpected DMA spacing of %u clocks\n", cycle - previous);
            ok = 0;
            break;
        }
        previous = cycle;
        ++count;
    }
    if (ferror(pcm) || !count) ok = 0;
    fclose(pcm);
    return ok;
}

int main(void)
{
    FILE *log = fopen("build/dac.csv", "r");
    char row[256];
    if (!log) {
        perror("build/dac.csv");
        return 1;
    }
    if (!check_call(log, LEFT, 55) || !check_call(log, CENTRE, 55) ||
        !check_call(log, RIGHT, 55) ||
        !check_call(log, LEFT, 55) || !check_call(log, RIGHT, 55) ||
        !check_call(log, LEFT, 58) || !check_call(log, RIGHT, 52)) return 1;
    while (fgets(row, sizeof row, log)) {
        if (strstr(row, ",dma,dac,")) {
            fprintf(stderr, "Unexpected extra DMA audio\n");
            return 1;
        }
    }
    if (ferror(log)) return 1;
    fclose(log);
    puts("DAC passed: seven calls, matching bytes, channels and timing");
    return 0;
}
