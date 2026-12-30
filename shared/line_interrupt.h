#include <im2.h>

/* Only the line interrupt writes this clock. */
static volatile uint32_t frame_clock;

IM2_DEFINE_ISR(line_isr)
{
    ++frame_clock;
}

static void start_frame_clock(void)
{
    /* With vector prefix zero, reserve the first 32 bytes of a page
       for two-byte handler addresses. Line uses vector 0. Examples
       13 and 23 add CTC 1 at vector 8. Allow up to 255 bytes of padding. */
    static uint8_t storage[255 + 32];
    uint16_t page = ((uint16_t)storage + 255) & 0xff00;

    ZXN_WRITE_REG(REG_INTERRUPT_ENABLE_0, 0);
    ZXN_WRITE_REG(REG_INTERRUPT_ENABLE_1, 0);
    ZXN_WRITE_REG(REG_INTERRUPT_ENABLE_2, 0);
    im2_init((void *)page);
    im2_install_isr(0, line_isr);

    /* Keep the NMI setting, select hardware IM 2 and set line bit 8
       to zero. Enable just the line interrupt, leaving the ULA off. */
    ZXN_WRITE_REG(REG_INTERRUPT_CONTROL,
        (ZXN_READ_REG(REG_INTERRUPT_CONTROL) & RIC_ENABLE_STACKLESS_NMI) | RIC_MODE_HW_IM2);
    ZXN_WRITE_REG(REG_LINE_INTERRUPT_CONTROL, RLIC_DISABLE_ULA_INTERRUPT);
    ZXN_WRITE_REG(REG_LINE_INTERRUPT_VALUE_L, 224);
    ZXN_WRITE_REG(REG_INTERRUPT_STATUS_0, RI0_LINE);  /* Clear any old request. */
    ZXN_WRITE_REG(REG_INTERRUPT_ENABLE_0, RI0_LINE);
}

static uint32_t wait_for_frame(uint32_t last, uint8_t gap)
{
    uint32_t now;
    /* Take a coherent four-byte snapshot. If the frame has already
       arrived, use it straight away. Otherwise EI delays acceptance
       until after HALT, so an interrupt cannot slip between the two. */
    intrinsic_di();
    for (;;) {
        /* A music interrupt can also wake HALT in 13 and 23. */
        now = frame_clock;
        if (now - last >= gap) break;
        __asm__("ei\n\thalt\n\tdi");
    }
    intrinsic_ei();
    return now;
}
