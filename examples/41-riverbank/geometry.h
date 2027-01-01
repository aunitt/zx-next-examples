/* Include the water and the opposite shore in the world width.
   The last place Pip can stand is on the near bank. */
enum {
    LANE_COLS = 440, LAST_CAMERA = (LANE_COLS - 40) * 8,
    CLEARING = LAST_CAMERA - 320,
#ifdef WIDE_RIVER
    /* The water begins at 45. Leave twelve pixels for Pip's paws
       on the lip at 44. Shift the right limit into a single byte. */
    LANDING_X = 32, LEAD_START = LAST_CAMERA - 736, RIGHT_ORIGIN = 160,
#else
    LANDING_X = 90, LEAD_START = LAST_CAMERA - 512, RIGHT_ORIGIN = 0,
#endif
    PATH_HEIGHT = 18
};
