#include <arch/zxn/copper.h>

/* z88dk's CU_* macros pack the first byte in the low half of the word.
   Each write to NextReg $60 advances the Copper RAM address by one. */
static void write_copper(uint16_t instruction)
{
    ZXN_WRITE_REG(REG_COPPER_DATA, (uint8_t)instruction);
    ZXN_WRITE_REG(REG_COPPER_DATA, instruction >> 8);
}

#ifdef BIRDSONG
#include "bird.h"
#else
#define emit write_copper
#endif

/* These MOVEs select one entry in the selected palette and send its nine bits
   as RRRGGGBB then B, just like load_dusk_palette() on the CPU. */
static void paint(uint8_t index, uint16_t rgb)
{
    emit(CU_MOVE(REG_PALETTE_INDEX, index));
    emit(CU_MOVE(REG_PALETTE_VALUE_16, rgb >> 1));
    emit(CU_MOVE(REG_PALETTE_VALUE_16, rgb & 1));
}
