; Bank 16 now holds the finished 440-column path and its first tiles.
SECTION BANK_16
    BINARY "build/lane.bin"
    defs 8192 - 440*17
    BINARY "build/path.bin"
SECTION BANK_17
    BINARY "build/bank.bin"
    BINARY "build/dusk.bin"
    BINARY "build/edges.bin"

; Five 16 KiB banks of mirrored trees, five of river.
SECTION BANK_43
    BINARY "build/exit0.bin"
SECTION BANK_44
    BINARY "build/exit1.bin"
SECTION BANK_45
    BINARY "build/exit2.bin"
SECTION BANK_46
    BINARY "build/exit3.bin"
SECTION BANK_47
    BINARY "build/exit4.bin"
SECTION BANK_48
    BINARY "build/river0.bin"
SECTION BANK_49
    BINARY "build/river1.bin"
SECTION BANK_50
    BINARY "build/river2.bin"
SECTION BANK_51
    BINARY "build/river3.bin"
SECTION BANK_52
    BINARY "build/river4.bin"
SECTION BANK_53
    BINARY "build/waves0.bin"
SECTION BANK_54
    BINARY "build/waves1.bin"

; Patch the two MOVEs after the second DAC refill and before raster
; line 87. HL points at the next displacement, DE at its Copper slot.
SECTION code_user
PUBLIC _write_water
EXTERN _scroll_x, _water_slot
_write_water:
    ld de,_water_slot
    ld b,68
strip:
    ld a,(de)
    ld c,a
    inc de
    ld a,(de)
    inc de
    or $c0
    nextreg $62,a
    ld a,c
    nextreg $61,a
    ld a,(hl)
    inc hl
    push hl
    ld hl,(_scroll_x)
    add hl,a
    bit 7,a
    jr z,positive
    dec h
    bit 7,h
    jr z,write_x
    ; Wrapped to the left. Add 320.
    ld a,l
    add a,64
    ld l,a
    ld h,1
    jr write_x
positive:
    ld a,h
    or a
    jr z,write_x
    ld a,l
    cp 64
    jr c,write_x
    ; 320..334 wrap to 0..14.
    sub 64
    ld l,a
    ld h,0
write_x:
    ld a,l
    nextreg $60,a
    nextreg $60,$71
    ld a,h
    nextreg $60,a
    pop hl
    djnz strip
    ret

; Process the live part of a run, then pad with the DAC midpoint.
; HL walks the slot addresses. DE walks the samples. BC counts down.
PUBLIC _write_pairs
EXTERN _pair_count, _live_count, _samples, _gains
_write_pairs:
    ld de,(_samples)
    ld a,(_pair_count)
    ld b,a
    ld a,(_live_count)
    ld c,a
pair_loop:
    ld a,(hl)
    nextreg $61,a
    inc hl
    ld a,(hl)
    or $c0
    nextreg $62,a
    inc hl
    push hl
    ld a,c
    or a
    ld l,128
    jr z,volume
    dec c
    ld a,(de)
    inc de
    ld l,a
volume:
    ld a,(_gains)
    or $40
    ld h,a
    ld a,(hl)
    nextreg $60,a
    nextreg $60,$2e
    ld a,(_gains+1)
    or $40
    ld h,a
    ld a,(hl)
    nextreg $60,a
    pop hl
    djnz pair_loop
    ret
