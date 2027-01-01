/* Keep Example 28's RAMP steering, even in the air. */
static int8_t leap(World *scene, int8_t input)
{
    static int8_t facing = 1;
    int8_t pixel = move_pixel(&motion, input, 0);
    uint8_t was_airborne = jump.height != 0;
    uint8_t down = in_key_pressed(IN_KEY_SCANCODE_SPACE) || (IO_1F & 0x10);

#ifdef FINITE_LANE
    /* No walking in place or stored momentum against an end stop. */
    if (blocked(scene->fox, pixel)) {
        motion.velocity = motion.fraction = 0;
        input = pixel = 0;
    }
#endif
    if (pixel) facing = pixel;
    jump_frame(&jump, down);
#ifdef FALLEN_LOG
    int8_t allowed = log_step(scene->fox, pixel, &motion, &jump);
    if (pixel && !allowed) input = 0;  /* Rest against the log even with a direction held. */
    pixel = allowed;
    knock_pending = hits_log(scene->fox, pixel, was_airborne || jump.height);
#endif
    if (jump.height) {
        /* Neither pose is a paw contact, so no footsteps in flight. */
        direction = facing;
        pose = jump.speed >= 0 ? RISING : FALLING;
    } else if (was_airborne) {
        /* Restart the gait on landing. The first walking pose makes
           one soft contact if we land moving. */
        animate_fox(0);
        if (pixel) animate_fox(pixel);
    } else if (pixel || (!motion.velocity && !input)) {
        animate_fox(pixel);
    }
    return move_fox(scene, pixel);
}
