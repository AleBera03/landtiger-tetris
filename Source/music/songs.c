#include "music.h"

/*
 * Every song has up to three tracks (tune, harmony, bass), one line = one bar.
 * The tracks of a song must have the same total duration.
 * A track that is not used is 0, with length 0.
 */

#define LEN(track) (sizeof(track) / sizeof(track[0]))

#define S  time_16th
#define E  time_8th
#define Q  time_4th
#define QD time_4th_dotted
#define H  time_half
#define HD time_half_dotted
#define W  time_whole

// The speaker of the board is almost mute below 500 Hz and resonates above 1100 Hz,
// so the tune stays between D5 and C6. Two voices are enough: the third is not used.

// background melody
// a light lounge tune in G major, 4/4, form A B, 16 bars

// one bar of accompaniment: the same note on the second and on the fourth beat
#define COMP(note) {REST, Q}, {note, Q}, {REST, Q}, {note, Q}

static const NOTE backgrd_tune[] = {
	{NOTE_B5, Q}, {NOTE_A5, E}, {NOTE_G5, E}, {REST, E}, {NOTE_E5, E}, {NOTE_G5, Q},
	{NOTE_FS5, E}, {NOTE_G5, E}, {REST, E}, {NOTE_D5, E}, {REST, H},
	{NOTE_C6, Q}, {NOTE_B5, E}, {NOTE_A5, E}, {REST, E}, {NOTE_FS5, E}, {NOTE_A5, Q},
	{NOTE_GS5, E}, {NOTE_A5, E}, {REST, E}, {NOTE_E5, E}, {REST, H},
	{NOTE_B5, Q}, {NOTE_A5, E}, {NOTE_G5, E}, {REST, E}, {NOTE_E5, E}, {NOTE_G5, Q},
	{NOTE_D5, Q}, {NOTE_G5, Q}, {NOTE_B5, QD}, {NOTE_AS5, E},
	{NOTE_A5, Q}, {NOTE_G5, E}, {NOTE_FS5, E}, {REST, E}, {NOTE_E5, E}, {NOTE_FS5, Q},
	{NOTE_G5, Q}, {REST, Q}, {NOTE_G5, E}, {NOTE_G5, E}, {REST, Q},

	{NOTE_E5, Q}, {NOTE_G5, E}, {NOTE_C6, QD}, {NOTE_B5, Q},
	{NOTE_A5, QD}, {NOTE_G5, E}, {NOTE_E5, H},
	{NOTE_D5, Q}, {NOTE_G5, E}, {NOTE_B5, QD}, {NOTE_A5, Q},
	{NOTE_G5, QD}, {NOTE_E5, E}, {NOTE_D5, H},
	{NOTE_E5, Q}, {NOTE_G5, E}, {NOTE_C6, QD}, {NOTE_B5, Q},
	{NOTE_A5, QD}, {NOTE_G5, E}, {NOTE_DS5, H},
	{NOTE_D5, E}, {NOTE_E5, E}, {NOTE_FS5, E}, {NOTE_G5, E}, {NOTE_A5, E}, {REST, E}, {NOTE_FS5, Q},
	{NOTE_G5, HD}, {REST, Q}
};

static const NOTE backgrd_harmony[] = {
	COMP(NOTE_D5),
	COMP(NOTE_B4),
	COMP(NOTE_E5),
	COMP(NOTE_C5),
	COMP(NOTE_D5),
	COMP(NOTE_D5),
	COMP(NOTE_C5),
	COMP(NOTE_D5),

	COMP(NOTE_E5),
	COMP(NOTE_C5),
	COMP(NOTE_D5),
	COMP(NOTE_B4),
	COMP(NOTE_E5),
	COMP(NOTE_C5),
	COMP(NOTE_C5),
	{REST, Q}, {NOTE_D5, Q}, {REST, H}
};

const MELODY backgrd_melody = {
	{backgrd_tune, backgrd_harmony, 0},
	{LEN(backgrd_tune), LEN(backgrd_harmony), 0},
	120,
	{110, 60, 0},
	&backgrd_melody
};


// Game over: four falling chords, then silence

static const NOTE gameover_tune[] = {
	{NOTE_F6, S}, {NOTE_E6, S}, {NOTE_D6, E}, {NOTE_C6, H}
};
static const NOTE gameover_harmony[] = {
	{NOTE_C6, S}, {NOTE_C6, S}, {NOTE_B5, E}, {NOTE_G5, H}
};
static const NOTE gameover_bass[] = {
	{NOTE_GS5, S}, {NOTE_G5, S}, {NOTE_G5, E}, {NOTE_DS5, H}
};

const MELODY gameover_melody = {
	{gameover_tune, gameover_harmony, gameover_bass},
	{LEN(gameover_tune), LEN(gameover_harmony), LEN(gameover_bass)},
	120,
	{160, 160, 160},
	0
};
