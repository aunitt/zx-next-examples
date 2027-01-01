/* Each drawing holds sixteen rows of sixteen pixels and the final
   zero byte of the C string. The sprite port takes only the pixels.
   Keep these fields in the same order as the drawings in fox_bank.c. */
typedef char Drawing[16 * 16 + 1];
typedef struct {
    Drawing keycaps[2];
    Drawing sign_art;
    Drawing apple_art;
    Drawing puff_art[3];
    Drawing log_art;
#ifdef POSITIONAL_BIRD
    Drawing wren[2];
    Drawing nest;
#endif
} Props;
