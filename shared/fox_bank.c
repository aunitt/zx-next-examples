/* Only the drawings compiled in this file go into NEX bank 18.
   Palettes, game state and interrupt handlers stay resident. */
#pragma constseg BANK_18
#include "grouped_fox_art.h"

#ifdef BANKED_PROPS
#include "props.h"
/* Append eight smaller drawings immediately after the last fox pose. */
static const Props props = {
    {
#include "keys.inc"
    },
#include "sign.inc"
#include "pickup/apple.inc"
    {
#include "pickup/puff.inc"
    },
#include "log/log.inc"
};
#endif
