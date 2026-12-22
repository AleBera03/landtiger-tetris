#ifndef MUSIC_H
#define MUSIC_H

#include <stdint.h>

/* 0: music active; 1: music unactive*/
#define NO_MUSIC 1

/*
 * DDS (Direct Digital Synthesis) on TIMER2 + DAC.
 *
 * TIMER2 runs at a FIXED rate (SAMPLE_RATE) whatever the notes are. At every
 * interrupt each voice moves forward in the sine table by its own "step", and
 * the sum of the voices goes to the DAC. Pitch depends on the step, not on the
 * timer period: this is what makes several notes at once possible.
 *
 * The same interrupt also counts the duration of the notes, so neither the RIT
 * nor TIMER3 is involved in the audio.
 */

#define TIMER_FREQUENCY 25000000  // PCLK of TIMER2 (CCLK/4)

#ifdef SIMULATOR
	#define SAMPLE_RATE 10000       // the emulator is slow -> half of the interrupts
#else
	#define SAMPLE_RATE 20000
#endif

#define MELODY_VOICES 3           // voices of a song (tune, harmony, bass)

/*
 * Volumes, in 1/1024 of the DAC range. Each song has its own, one for each track
 * (see songs.c); this one is for the sound effects.
 * To never clip (sum of the volumes of the tracks) + VOLUME_EFFECTS <= 1024
 */
#define VOLUME_EFFECTS  160

#define EFFECTS_BPM 120           // speed used to read the duration of the effects

/*
 * Durations in ticks (48 ticks = one quarter note): real length depends on the
 * bpm of the song. A dotted note lasts one and a half times the plain one.
 */
typedef enum note_durations
{
	time_32nd          = 6,
	time_16th          = 12,
	time_8th           = 24,
	time_4th           = 48,
	time_half          = 96,
	time_whole         = 192,

	time_16th_dotted   = 18,
	time_8th_dotted    = 36,
	time_4th_dotted    = 72,
	time_half_dotted   = 144
} NOTE_DURATION;

#define TICKS_PER_QUARTER time_4th

/*
 * phase step of a note: the phase is a 32 bit counter and 2^32 is a full period
 * of the sine, so step = freq * 2^32 / SAMPLE_RATE
 */
#define NOTE_ENTRY(freq) ((freq) * (uint32_t)(4294967296ULL / SAMPLE_RATE))

// phase steps of the musical notes (B0 to DS8)
typedef enum frequencies
{
	NOTE_B0  = NOTE_ENTRY(31),
	NOTE_C1  = NOTE_ENTRY(33),
	NOTE_CS1 = NOTE_ENTRY(35),
	NOTE_D1  = NOTE_ENTRY(37),
	NOTE_DS1 = NOTE_ENTRY(39),
	NOTE_E1  = NOTE_ENTRY(41),
	NOTE_F1  = NOTE_ENTRY(44),
	NOTE_FS1 = NOTE_ENTRY(46),
	NOTE_G1  = NOTE_ENTRY(49),
	NOTE_GS1 = NOTE_ENTRY(52),
	NOTE_A1  = NOTE_ENTRY(55),
	NOTE_AS1 = NOTE_ENTRY(58),
	NOTE_B1  = NOTE_ENTRY(62),
	NOTE_C2  = NOTE_ENTRY(65),
	NOTE_CS2 = NOTE_ENTRY(69),
	NOTE_D2  = NOTE_ENTRY(73),
	NOTE_DS2 = NOTE_ENTRY(78),
	NOTE_E2  = NOTE_ENTRY(82),
	NOTE_F2  = NOTE_ENTRY(87),
	NOTE_FS2 = NOTE_ENTRY(93),
	NOTE_G2  = NOTE_ENTRY(98),
	NOTE_GS2 = NOTE_ENTRY(104),
	NOTE_A2  = NOTE_ENTRY(110),
	NOTE_AS2 = NOTE_ENTRY(117),
	NOTE_B2  = NOTE_ENTRY(123),
	NOTE_C3B = NOTE_ENTRY(127),
	NOTE_C3  = NOTE_ENTRY(131),
	NOTE_CS3 = NOTE_ENTRY(139),
	NOTE_D3  = NOTE_ENTRY(147),
	NOTE_DS3 = NOTE_ENTRY(156),
	NOTE_E3  = NOTE_ENTRY(165),
	NOTE_F3  = NOTE_ENTRY(175),
	NOTE_FS3 = NOTE_ENTRY(185),
	NOTE_G3  = NOTE_ENTRY(196),
	NOTE_GS3 = NOTE_ENTRY(208),
	NOTE_A3  = NOTE_ENTRY(220),
	NOTE_AS3 = NOTE_ENTRY(233),
	NOTE_B3  = NOTE_ENTRY(247),
	NOTE_C4  = NOTE_ENTRY(262),
	NOTE_CS4 = NOTE_ENTRY(277),
	NOTE_D4  = NOTE_ENTRY(294),
	NOTE_DS4 = NOTE_ENTRY(311),
	NOTE_E4  = NOTE_ENTRY(330),
	NOTE_F4  = NOTE_ENTRY(349),
	NOTE_FS4 = NOTE_ENTRY(370),
	NOTE_G4  = NOTE_ENTRY(392),
	NOTE_GS4 = NOTE_ENTRY(415),
	NOTE_A4  = NOTE_ENTRY(440),
	NOTE_AS4 = NOTE_ENTRY(466),
	NOTE_B4  = NOTE_ENTRY(494),
	NOTE_C5  = NOTE_ENTRY(523),
	NOTE_CS5 = NOTE_ENTRY(554),
	NOTE_D5  = NOTE_ENTRY(587),
	NOTE_DS5 = NOTE_ENTRY(622),
	NOTE_E5  = NOTE_ENTRY(659),
	NOTE_F5  = NOTE_ENTRY(698),
	NOTE_FS5 = NOTE_ENTRY(740),
	NOTE_G5  = NOTE_ENTRY(784),
	NOTE_GS5 = NOTE_ENTRY(831),
	NOTE_A5  = NOTE_ENTRY(880),
	NOTE_AS5 = NOTE_ENTRY(932),
	NOTE_B5  = NOTE_ENTRY(988),
	NOTE_C6  = NOTE_ENTRY(1047),
	NOTE_CS6 = NOTE_ENTRY(1109),
	NOTE_D6  = NOTE_ENTRY(1175),
	NOTE_DS6 = NOTE_ENTRY(1245),
	NOTE_E6  = NOTE_ENTRY(1319),
	NOTE_F6  = NOTE_ENTRY(1397),
	NOTE_FS6 = NOTE_ENTRY(1480),
	NOTE_G6  = NOTE_ENTRY(1568),
	NOTE_GS6 = NOTE_ENTRY(1661),
	NOTE_A6  = NOTE_ENTRY(1760),
	NOTE_AS6 = NOTE_ENTRY(1865),
	NOTE_B6  = NOTE_ENTRY(1976),
	NOTE_C7  = NOTE_ENTRY(2093),
	NOTE_CS7 = NOTE_ENTRY(2217),
	NOTE_D7  = NOTE_ENTRY(2349),
	NOTE_DS7 = NOTE_ENTRY(2489),
	NOTE_E7  = NOTE_ENTRY(2637),
	NOTE_F7  = NOTE_ENTRY(2794),
	NOTE_FS7 = NOTE_ENTRY(2960),
	NOTE_G7  = NOTE_ENTRY(3136),
	NOTE_GS7 = NOTE_ENTRY(3322),
	NOTE_A7  = NOTE_ENTRY(3520),
	NOTE_AS7 = NOTE_ENTRY(3729),
	NOTE_B7  = NOTE_ENTRY(3951),
	NOTE_C8	 = NOTE_ENTRY(4186),
	NOTE_CS8 = NOTE_ENTRY(4435),
	NOTE_D8	 = NOTE_ENTRY(4699),
	NOTE_DS8 = NOTE_ENTRY(4978),

	REST = 0	// DO NOT SOUND
} FREQUENCY;

typedef struct
{
	FREQUENCY freq;             // phase step of the note (or REST)
	NOTE_DURATION duration;     // duration in ticks
} NOTE;

// a song is one independent sequence of notes for each voice
// chords come out from the voices playing at the same time
typedef struct melody
{
	const NOTE *track[MELODY_VOICES];
	uint16_t len[MELODY_VOICES];  // number of notes of each track
	uint16_t bpm;                 // quarter notes per minute
	uint16_t volume[MELODY_VOICES];   // volume of each track
	const struct melody *next;    // what to play at the end (itself = loop, 0 = nothing)
} MELODY;

/* music.c */
void music_init(void);
void playNote(NOTE note);                // sound effect
void start_melody(const MELODY *mel);
void stop_melody(void);

/* songs.c */
extern const MELODY backgrd_melody, gameover_melody;

#endif
/* EOF */
