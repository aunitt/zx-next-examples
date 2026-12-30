/* Measure both speakers in the mixed JNEXT WAV. Lowercase means a
   slight bias, uppercase a stronger one. A hard pan fails as well. */
#include <stdio.h>
#include <string.h>

enum { RATE = 44100, GAP = RATE / 20 };
static const char expected[] = "CrrRRR" "RrrCllL" "LllC";

static unsigned word(const unsigned char *p)
{
    return p[0] + 256u * p[1];
}

static int pcm(const unsigned char *p)
{
    int value = word(p);
    return value >= 32768 ? value - 65536 : value;
}

static char position(double left, double right)
{
    if (!left || !right) return '?';
    double ratio = left > right ? left / right : right / left;
    /* Ratios of total squared samples. The camera limits give about
       twice the energy on the near side, roughly a 3 dB difference. */
    if (ratio < 1.05) return 'C';
    if (ratio < 1.15 || ratio > 3.0) return '?';
    if (ratio < 1.6) return left > right ? 'l' : 'r';
    return left > right ? 'L' : 'R';
}

static int check(FILE *wav)
{
    unsigned char header[44], sample[4];
    unsigned count = 0, silence = GAP, start = 0, time = 0;
    double left = 0, right = 0;
    size_t bytes;

    /* JNEXT 1.5.46 writes a 44-byte header and stereo 16-bit PCM.
       Skip the music up to 2.2 s, inside the pause at either rate. */
    if (fread(header, 1, sizeof header, wav) != sizeof header ||
        memcmp(header, "RIFF", 4) || memcmp(header + 8, "WAVEfmt ", 8) ||
        word(header + 20) != 1 || word(header + 22) != 2 ||
        word(header + 24) != RATE || word(header + 26) != 0 ||
        word(header + 34) != 16 || memcmp(header + 36, "data", 4) ||
        fseek(wav, 4 * (RATE * 22 / 10), SEEK_CUR)) return 0;

    while ((bytes = fread(sample, 1, 4, wav)) == 4) {
        int l = pcm(sample), r = pcm(sample + 2);
        ++time;
        if (l || r) {
            if (silence >= GAP) start = time;
            silence = 0;
            left += (double)l * l;
            right += (double)r * r;
        } else if (++silence == GAP) {
            unsigned length = time - start - GAP + 1;
            char side = position(left, right);
            /* Six 20 ms ticks. Average RMS across both speakers should
               stay between 40 and 125 PCM units (about -58 to -48 dBFS).
               Compare squared values to avoid needing a square root. */
            if (count >= sizeof expected - 1 || side != expected[count] ||
                length < RATE / 10 || length > RATE * 14 / 100 ||
                left + right < 2.0 * length * 40 * 40 ||
                left + right > 2.0 * length * 125 * 125) {
                fprintf(stderr, "Unexpected step %u, position %c, %u samples, energy %.0f/%.0f\n",
                        count + 1, side, length, left, right);
                return 0;
            }
            ++count;
            left = right = 0;
        }
    }
    return !bytes && !ferror(wav) && count == sizeof expected - 1 && silence >= GAP;
}

int main(int argc, char **argv)
{
    if (argc != 2) return 1;
    FILE *wav = fopen(argv[1], "rb");
    if (!wav) return 1;
    int ok = check(wav);
    fclose(wav);
    if (!ok) {
        fprintf(stderr, "Expected %s followed by silence in %s\n", expected, argv[1]);
        return 1;
    }
    printf("Footstep balance passed in %s (%s)\n", argv[1], expected);
    return 0;
}
