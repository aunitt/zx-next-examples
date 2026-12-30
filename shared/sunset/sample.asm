; Reuse the short reply from Example 11 without copying the raw file.
SECTION BANK_19
bird:
    BINARY "../11-dac-birdsong/reply.raw"
bird_end:
SECTION rodata_user
PUBLIC _bird_length
_bird_length:
    defw bird_end - bird
