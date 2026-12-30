/* Bank 18 is free between the owl poses (16–17) and shadow screen
   (20–24). Each 16 KiB NEX bank contains two consecutive MMU pages. */
enum { FOX_BANK = 18, FOX_PAGE = 2 * FOX_BANK };
typedef char FoxPose[32][33];

/* This address means "fox drawings" only while both pages are mapped.
   The eighth drawing starts in the first page and ends in the second. */
static const FoxPose *const artwork = (const FoxPose *)0x4000;
static void load_artwork(void);

static void load_banked_artwork(void)
{
    uint8_t old2 = ZXN_READ_MMU2();
    uint8_t old3 = ZXN_READ_MMU3();

    /* setup_trail() has disabled interrupts. Code and stack stay above
       $8000 while the CPU temporarily loses sight of the tile data. */
    ZXN_WRITE_MMU2(FOX_PAGE);      /* $4000–$5fff */
    ZXN_WRITE_MMU3(FOX_PAGE + 1);  /* $6000–$7fff */
    load_artwork();

    /* The hardware now has all 40 patterns. Walking, turning and
       blinking only select patterns, so we can give both slots back. */
    ZXN_WRITE_MMU3(old3);
    ZXN_WRITE_MMU2(old2);
}
