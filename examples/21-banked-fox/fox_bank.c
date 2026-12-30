/* Put only the ten original drawings in NEX bank 18. Keeping them in
   their own translation unit leaves all other constants resident. */
#pragma constseg BANK_18
#include "../../shared/grouped_fox_art.h"
