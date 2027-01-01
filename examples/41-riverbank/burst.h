/* Keep the two deadlines from Example 39 even on a frame with a
   6 KiB tile change. Hand a whole run of addresses to crossing.asm. */
uint8_t pair_count, live_count;
const uint8_t *samples;
extern void write_pairs(const uint16_t *slots) __z88dk_fastcall;

static void refill(uint8_t first, uint8_t end)
{
    pair_count = end - first;
    if (!pair_count) return;
    live_count = played >= stop_at ? 0 : stop_at - played < pair_count ?
                 stop_at - played : pair_count;
    samples = (const uint8_t *)(WINDOW + played);
    write_pairs(sound_slot + first);
    played += pair_count;
}
