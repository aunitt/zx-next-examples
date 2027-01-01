static uint8_t palette_index(char c)
{
    if (c == '.') return 0;
    if (c <= '9') return c - '0';
    return c - 'A' + 10;
}
