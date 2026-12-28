static void wait_for_frame(void)
{
    /* The 192 picture lines and 32 lower border lines end just before
       line 224. If we're still on 224, wait for it to pass first so
       we can't count the same frame twice. */
    IO_NEXTREG_REG = REG_ACTIVE_VIDEO_LINE_L;
    while (IO_NEXTREG_DAT == 224) {}
    while (IO_NEXTREG_DAT != 224) {}
}
