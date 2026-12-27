/* Examples 03 and 04 use the same controls, positions and pose timing. */
enum {
    RIGHT_LIMIT = SCENE_WIDTH - FOX_SIZE,
    STEP_FRAMES = 4, BLINK_PERIOD = 128, BLINK_FRAMES = 6,
    LEFT_HELD = 2, RIGHT_HELD = 1
};

uint16_t x = RIGHT_LIMIT / 2;
int8_t direction;  /* -1 = walking left, 0 = idle, 1 = walking right */
uint8_t pose = FRONT;

static void configure_joystick(void)
{
    /* Socket 1 uses bits 7, 6 and 3. Keep the video and socket 2 settings.
       Mega Drive 1 already supplies directions on the same port. */
    const uint8_t socket1 = 0xc8;
    uint8_t settings = ZXN_READ_REG(REG_PERIPHERAL_1);
    if ((settings & socket1) != RP1_JOY1_MD_1)
        ZXN_WRITE_REG(REG_PERIPHERAL_1, (settings & ~socket1) | RP1_JOY1_KEMPSTON_1);
}

static uint8_t read_controls(void)
{
    /* All three sources put right in bit 0 and left in bit 1.
       Spectrum keys are active low, so invert the P/O keyboard row. */
    const uint16_t po_row = 0xdffe;
    const uint8_t extended_keys = 0xb0;
    uint8_t held = ~z80_inp(po_row);
    held |= ZXN_READ_REG(extended_keys);
    held |= IO_1F;  /* Kempston 1 */

    /* Classic cursor combinations also work on the original matrix. */
    if (in_key_pressed(IN_KEY_SCANCODE_CAPS)) {
        if (in_key_pressed(IN_KEY_SCANCODE_5)) held |= LEFT_HELD;
        if (in_key_pressed(IN_KEY_SCANCODE_8)) held |= RIGHT_HELD;
    }
    return held & (LEFT_HELD | RIGHT_HELD);
}

static void update_player(uint8_t held)
{
    static uint16_t ticks;  /* Refreshes spent in the current state. */
    int8_t next = 0;

    /* Opposite inputs cancel. Holding against an edge counts as idle. */
    if (held == LEFT_HELD && x > 0) next = -1;
    if (held == RIGHT_HELD && x < RIGHT_LIMIT) next = 1;

    if (next != direction) ticks = 0;
    direction = next;
    if (direction) {
        x += direction;
        pose = (ticks / STEP_FRAMES) % WALK_POSES;
    } else {
        pose = ticks % BLINK_PERIOD >= BLINK_PERIOD - BLINK_FRAMES ? BLINK : FRONT;
    }
    ++ticks;
}
