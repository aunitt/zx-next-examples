/* Host-side check of the mixed WAV written by JNEXT 1.5.46.
   A wrong speaker must fail even when the on-screen labels are right. */
#include <stdio.h>
#include <string.h>

enum { RATE = 44100, GAP = RATE / 20 };  /* 50 ms of silence splits steps. */

static unsigned little_endian(const unsigned char *p)
{
    return p[0] + 256u * p[1];
}

static int check(FILE *wav)
{
    /* Keys 1, 2, 3 followed by the walk on key 4. Each plays two
       footfalls per position. C means identical sound on both sides. */
    static const char expected[] = "LLCCRRLLCCRR";
    unsigned char header[44], sample[4];
    unsigned count = 0, active = 0, silence = GAP;
    size_t bytes;

    /* JNEXT writes a fixed 44-byte header, then pairs of 16-bit samples.
       We only compare them with each other and zero, in file byte order. */
    if (fread(header, 1, sizeof header, wav) != sizeof header ||
        memcmp(header, "RIFF", 4) || memcmp(header + 8, "WAVEfmt ", 8) ||
        little_endian(header + 20) != 1 ||  /* PCM */
        little_endian(header + 22) != 2 ||  /* stereo */
        little_endian(header + 24) != RATE || little_endian(header + 26) != 0 ||
        little_endian(header + 34) != 16 || memcmp(header + 36, "data", 4)) {
        fprintf(stderr, "Expected JNEXT stereo PCM, 44100 Hz, 16 bit\n");
        return 1;
    }

    while ((bytes = fread(sample, 1, 4, wav)) == 4) {
        int left = sample[0] || sample[1];
        int right = sample[2] || sample[3];
        if (!left && !right) {
            if (++silence == GAP) {
                /* Reject a stray click in place of a six-frame footfall. */
                if (active < RATE / 50) {
                    fprintf(stderr, "Footfall %u too short\n", count);
                    return 1;
                }
                active = 0;
            }
            continue;
        }
        if (silence >= GAP) {
            if (count == sizeof expected - 1) {
                fprintf(stderr, "Unexpected extra footfall\n");
                return 1;
            }
            ++count;
        }
        silence = 0;
        ++active;
        char side = expected[count - 1];
        if ((side == 'L' && right) || (side == 'R' && left) ||
            (side == 'C' && memcmp(sample, sample + 2, 2))) {
            fprintf(stderr, "Footfall %u expected %c, got L=%d R=%d\n",
                    count, side, left, right);
            return 1;
        }
    }
    if (bytes || ferror(wav) || silence < GAP || count != sizeof expected - 1) {
        fprintf(stderr, "Expected 12 footfalls followed by silence, got %u\n", count);
        return 1;
    }
    printf("Stereo passed: %s followed by silence\n", expected);
    return 0;
}

int main(int argc, char **argv)
{
    if (argc != 2) return 1;
    FILE *wav = fopen(argv[1], "rb");
    if (!wav) {
        perror(argv[1]);
        return 1;
    }
    int result = check(wav);
    fclose(wav);
    return result;
}
