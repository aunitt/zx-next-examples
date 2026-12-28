/* Foxglove Lane. Each bar has three lines of sixteen sixteenth notes.
   Read across in groups of four. A pitch starts a note, TIE carries
   it on without another attack, and OFF gives the voice a rest. */
enum { LEAD, PLUCK, BASS, VOICES };
enum { COLUMNS = 16, FRAMES_PER_COLUMN = 6 };

enum {
    OFF, TIE, Fs2, Gs2, A2, B2, Cs3, D3, E3, Fs3, Gs3, A3, B3,
    Cs4, D4, E4, Fs4, Gs4, A4, B4, Cs5, D5, E5, Fs5, Gs5, A5
};

/* Tone periods rounded for a 1.75 MHz AY clock. The 's' in Fs means
   sharp. The text screen shows the same note as F#. */
static const struct {
    char name[4];
    uint16_t period;
} pitches[] = {
    {" - ",   0}, {"   ",   0},
    {"F#2",1182}, {"G#2",1053}, {"A2 ", 994}, {"B2 ", 886},
    {"C#3", 789}, {"D3 ", 745}, {"E3 ", 664}, {"F#3", 591},
    {"G#3", 527}, {"A3 ", 497}, {"B3 ", 443}, {"C#4", 395},
    {"D4 ", 372}, {"E4 ", 332}, {"F#4", 296}, {"G#4", 263},
    {"A4 ", 249}, {"B4 ", 221}, {"C#5", 197}, {"D5 ", 186},
    {"E5 ", 166}, {"F#5", 148}, {"G#5", 132}, {"A5 ", 124}
};

static const uint8_t score[][VOICES][COLUMNS] = {
    /* 1. Drop from F# to A, then skip back up. */
    {
        {Fs5, TIE, TIE,  E5,   Cs5, TIE,  A4, TIE,   OFF,  A4,  B4, TIE,   Cs5, TIE,  E5, TIE},
        {OFF, OFF,  A3, TIE,    D4, TIE, Fs4, TIE,    A4, TIE, Fs4, TIE,    E4, TIE,  A3, TIE},
        { D3, TIE, TIE, OFF,   OFF, OFF,  A2, TIE,    D3, TIE, OFF, OFF,    A2, TIE, Cs3, TIE}
    },
    /* 2. Leave room for the pluck to answer. */
    {
        { B4, TIE, TIE, TIE,   OFF, Gs4,  B4, TIE,    E5, TIE, TIE, TIE,   OFF, OFF,  D5, TIE},
        {Gs3, TIE,  B3, TIE,    E4, TIE, OFF, OFF,    B3, TIE,  E4, TIE,   Gs4,  B4, Gs4, TIE},
        { E3, TIE, TIE, OFF,    B2, TIE, OFF, OFF,    E3, TIE, OFF,  B2,   TIE, OFF,  E3, TIE}
    },
    /* 3. Repeat the opening rhythm one step lower. */
    {
        { E5, TIE, TIE, Cs5,    B4, TIE, Gs4, TIE,   OFF, Gs4,  A4, TIE,    B4, TIE, Cs5, TIE},
        {OFF, OFF, Gs3, TIE,   Cs4, TIE,  E4, TIE,   Gs4, TIE,  E4, TIE,    B3, TIE,  E4, TIE},
        {Cs3, TIE, TIE, OFF,   OFF, OFF, Gs2, TIE,   Cs3, TIE, OFF, OFF,   Gs2, TIE, Cs3, TIE}
    },
    /* 4. A short descent, then a pickup to the second half. */
    {
        { A4, TIE, TIE, TIE,   Cs5, TIE,  A4, Gs4,   Fs4, TIE, TIE, OFF,   OFF,  A4, Cs5,  E5},
        { A3, TIE, Cs4, TIE,   Fs4, TIE, OFF, OFF,   Cs4, TIE,  E4, TIE,   Fs4, TIE, OFF, OFF},
        {Fs2, TIE, TIE, OFF,   Cs3, TIE, OFF, OFF,   Fs3, TIE, OFF, OFF,    E3, TIE, Cs3, TIE}
    },
    /* 5. Same start as bar 1, this time climbing to A. */
    {
        {Fs5, TIE, TIE,  E5,   Cs5, TIE,  A4, TIE,   OFF, Cs5,  E5, TIE,   Fs5, TIE,  A5, TIE},
        {OFF, OFF,  A3, TIE,    D4, TIE, Fs4, TIE,    A4, TIE, Fs4, TIE,    E4, TIE,  A3, TIE},
        { D3, TIE, TIE, OFF,   OFF, OFF,  A2, TIE,    D3, TIE, OFF, OFF,    A2, TIE, Cs3, TIE}
    },
    /* 6. B minor, then E. */
    {
        {Fs5, TIE, TIE, TIE,    D5, TIE,  B4, TIE,   OFF,  B4,  D5, TIE,    E5, TIE, Gs5, TIE},
        {Fs3, TIE,  B3, TIE,    D4, TIE, Fs4, TIE,   Gs3, TIE,  B3, TIE,    E4, TIE,  B3, TIE},
        { B2, TIE, TIE, OFF,   Fs3, TIE, OFF, OFF,    E3, TIE, TIE, OFF,    B2, TIE,  E3, TIE}
    },
    /* 7. Let the melody hang over the moving bass. */
    {
        { A5, TIE, TIE, TIE,   TIE,  E5, Cs5, TIE,    B4, TIE, Cs5, TIE,    A4, TIE, TIE, OFF},
        { A3, TIE, Cs4, TIE,    E4, TIE,  A4, TIE,   Fs4, TIE,  E4, TIE,   Cs4, TIE,  A3, TIE},
        { A2, TIE, TIE, OFF,    E3, TIE, OFF, OFF,   Fs3, TIE, OFF, OFF,    E3, TIE, Cs3, TIE}
    },
    /* 8. A little space before the run back into bar 1. */
    {
        {OFF, OFF,  B4, TIE,   Cs5, TIE,  E5, TIE,    D5, TIE, TIE, OFF,    B4, Cs5,  D5,  E5},
        { D4, TIE, Fs4, TIE,    A4, TIE, Fs4, TIE,   Gs4, TIE,  E4, TIE,    B3, TIE, OFF, OFF},
        { D3, TIE, TIE, OFF,    A2, TIE, OFF, OFF,    E3, TIE, OFF, OFF,    B2, TIE,  E3, TIE}
    }
};

#define BARS (sizeof score / sizeof score[0])
