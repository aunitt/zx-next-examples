/* The river and its reflection must travel together. Switch the
   landscape from half speed to full speed for the last screen. */
static uint16_t landscape_x(uint16_t camera)
{
    return camera < CLEARING ? camera / 2 : camera - CLEARING / 2;
}

enum { EXIT_PAGE = 2*43 };
