; Append the packed sprites after the river tiles, colours and edges.
; The loader maps the first 8 KiB of bank 17 at $4000.
SECTION BANK_17
PUBLIC _ferry_pixels
pixels:
    BINARY "build/ferry.bin"
defc _ferry_pixels = $4000 + (pixels & $1fff)
