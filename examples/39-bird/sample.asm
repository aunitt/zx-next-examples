; Page 38 holds the resampled call, page 39 the volume tables.
SECTION BANK_19
bird:
    BINARY "build/twitter.bin"
bird_end:
    defs 8192 - (bird_end - bird)
    BINARY "build/volume.bin"
SECTION rodata_user
PUBLIC _bird_length
_bird_length:
    defw bird_end - bird

; Only the inner copy needs assembly. At 60 Hz the line interrupt
; leaves 40 scanlines before the Copper plays the first sample.
SECTION code_user
PUBLIC _write_pair
EXTERN _pair_sample, _gains

_write_pair:
    ; Fastcall supplies the Copper byte address in HL. Keep the
    ; run-at-VBI mode bits set, just like seek_copper in bird.h.
    ld a,h
    or $c0
    nextreg $62,a
    ld a,l
    nextreg $61,a

    ; Each volume row occupies 256 bytes starting at $4000.
    ; L selects the same sample in both rows. Only H changes.
    ld a,(_pair_sample)
    ld l,a
    ld a,(_gains)
    or $40
    ld h,a
    ld a,(hl)
    nextreg $60,a       ; left level
    nextreg $60,$2e     ; preserve the next MOVE's register byte
    ld a,(_gains+1)
    or $40
    ld h,a
    ld a,(hl)
    nextreg $60,a       ; right level
    ret
