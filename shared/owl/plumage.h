static void plumage(void)
{
    /* A dot in owl.txt encodes transparent zero. Colours 1..F use entries 33..47. */
    static const uint16_t colours[] = {
        0x041,0x08a,0x0ca,0x112,0x15a,0x1a2,0x1eb,0x1f4,
        0x1fe,0x1e9,0x199,0x08b,0x0d3,0x11c,0x1ac
    };
    ZXN_WRITE_REG(REG_PALETTE_CONTROL, RPC_SELECT_LAYER_2_PALETTE_0);
    ZXN_WRITE_REG(REG_PALETTE_INDEX, 33);
    for (uint8_t i = 0; i < sizeof colours / sizeof colours[0]; ++i) {
        ZXN_WRITE_REG(REG_PALETTE_VALUE_16, colours[i] >> 1);
        ZXN_WRITE_REG(REG_PALETTE_VALUE_16, colours[i] & 1);
    }
}
