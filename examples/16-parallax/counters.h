/* Extend the existing sprite font by four patterns. The fraction
   beside SKY shows how far the mountains move per camera pixel. */
enum {
    SKY_LABEL = CAM_LABEL + 3, SLASH = SKY_LABEL + 3,
    SKY_SLOT = CAMERA_SLOT + 6, RATE_SLOT = SKY_SLOT + 6
};

static void load_sky_label(void)
{
    static const uint8_t rows[][6] = {
        {7,8,6,1,1,14}, {9,10,12,12,10,9}, {9,9,6,2,2,2}, /* SKY */
        {1,1,2,4,8,8} /* / */
    };
    uint8_t i;
    for (i = 0; i < 4; ++i) load_glyph(SKY_LABEL + i, rows[i], 4, 8);
}

static void show_counters(uint16_t camera, uint16_t sky, uint8_t full_speed)
{
    show_number(CAMERA_SLOT, 30, CAM_LABEL, camera);
    show_number(SKY_SLOT, 205, SKY_LABEL, sky);
    show_glyph(RATE_SLOT, 279, DIGIT_0 + 1);
    show_glyph(RATE_SLOT + 1, 289, SLASH);
    show_glyph(RATE_SLOT + 2, 299, DIGIT_0 + (full_speed ? 1 : 2));
}
