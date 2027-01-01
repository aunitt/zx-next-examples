/* Include the water and the opposite shore in the world width.
   The last place Pip can stand is on the near bank. */
enum {
    LANE_COLS = 440, LAST_CAMERA = (LANE_COLS - 40) * 8,
    CLEARING = LAST_CAMERA - 320, LEAD_START = LAST_CAMERA - 512,
    PATH_HEIGHT = 18
};
