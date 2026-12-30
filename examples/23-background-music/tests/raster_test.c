#include <assert.h>
#include <stdint.h>
#include <stdio.h>

/* Stand in for only the two Next registers. Each read consumes one
   sample. Unexpected extra polling fails immediately instead of hanging. */
enum { REG_ACTIVE_VIDEO_LINE_L, REG_ACTIVE_VIDEO_LINE_H,
       FOREST_Y = 149, TOP_BORDER = 32 };
static const uint16_t *sample;
static unsigned left;

static uint8_t read_line(uint8_t reg)
{
    uint16_t line;
    assert(left);
    --left;
    line = *sample++;
    return reg == REG_ACTIVE_VIDEO_LINE_L ? (uint8_t)line : line >> 8;
}

#define ZXN_READ_REG(reg) read_line(reg)
#include "../../../shared/owl/raster.h"

static void replay(void (*wait)(void), const uint16_t *lines, unsigned count)
{
    sample = lines;
    left = count;
    wait();
    assert(left == 0);  /* No early return either. */
}

int main(void)
{
    /* Low byte zero at 256 is still in the border. The music handler
       then runs across line zero. First available sky line is 1. */
    static const uint16_t sky[] = {224, 255, 256, 256, 310, 310, 1, 1};
    static const uint16_t hills[] = {110, 116, 118};
    static const uint16_t exact_sky[] = {0, 0};
    static const uint16_t exact_hills[] = {117};
    replay(wait_for_sky, sky, sizeof sky / sizeof sky[0]);
    replay(wait_for_foothills, hills, sizeof hills / sizeof hills[0]);
    replay(wait_for_sky, exact_sky, 2);
    replay(wait_for_foothills, exact_hills, 1);
    puts("Raster waits passed with and without an interrupt across the target");
    return 0;
}
