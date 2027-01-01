; Five Layer 2 banks, each holding 64 consecutive columns.
SECTION BANK_16
    BINARY "build/river0.bin"
SECTION BANK_17
    BINARY "build/river1.bin"
SECTION BANK_18
    BINARY "build/river2.bin"
SECTION BANK_19
    BINARY "build/river3.bin"
SECTION BANK_20
    BINARY "build/river4.bin"

SECTION rodata_user
PUBLIC _map_data, _tile_data, _sky_palette, _bank_palette
_map_data:
    BINARY "build/map.bin"
_tile_data:
    BINARY "build/tiles.bin"
_sky_palette:
    BINARY "build/dusk.bin"
_bank_palette:
    BINARY "build/land.bin"
