#include "music.h"
#include "../timer/timer.h"

#define DAC_CENTER      512         // middle of the 10 bit range = silence
#define FADE_SAMPLES    128         // fade in / fade out of each note (power of 2)
#define FADE_SHIFT      7           // log2(FADE_SAMPLES)
#define VOLUME_SHIFT    10          // volumes are in 1/1024
#define FRAC_SHIFT      8           // fractional bits of the samples of a voice
#define SPEAKER_SHIFT   8           // gains of speaker_table are in 1/256

// state of one voice
typedef struct
{
	const NOTE *track;
	uint32_t len, pos;              // length of the track, next note to play
	uint32_t samples_per_tick;      // from ticks to samples
	uint32_t phase, step;           // position in the sine period, speed
	int32_t speaker_gain;           // correction for the speaker, see speaker_table
	uint32_t elapsed, remaining;    // samples played / left in the current note
} VOICE;

static VOICE voices[MELODY_VOICES];
static VOICE effect;
static NOTE effect_note;
static const MELODY *current_melody = 0;
static uint32_t next_output = DAC_CENTER;

// 256 samples
// the index is just the 8 upper bits of the phase
static const int16_t SinTable[256] =
{
	   0,   13,   25,   38,   50,   63,   75,   87,  100,  112,  124,  136,  148,  160,  172,  184,
	 196,  207,  218,  230,  241,  252,  263,  273,  284,  294,  304,  314,  324,  334,  343,  352,
	 361,  370,  379,  387,  395,  403,  410,  418,  425,  432,  438,  445,  451,  456,  462,  467,
	 472,  477,  481,  485,  489,  492,  496,  499,  501,  503,  505,  507,  509,  510,  510,  511,
	 511,  511,  510,  510,  509,  507,  505,  503,  501,  499,  496,  492,  489,  485,  481,  477,
	 472,  467,  462,  456,  451,  445,  438,  432,  425,  418,  410,  403,  395,  387,  379,  370,
	 361,  352,  343,  334,  324,  314,  304,  294,  284,  273,  263,  252,  241,  230,  218,  207,
	 196,  184,  172,  160,  148,  136,  124,  112,  100,   87,   75,   63,   50,   38,   25,   13,
	   0,  -13,  -25,  -38,  -50,  -63,  -75,  -87, -100, -112, -124, -136, -148, -160, -172, -184,
	-196, -207, -218, -230, -241, -252, -263, -273, -284, -294, -304, -314, -324, -334, -343, -352,
	-361, -370, -379, -387, -395, -403, -410, -418, -425, -432, -438, -445, -451, -456, -462, -467,
	-472, -477, -481, -485, -489, -492, -496, -499, -501, -503, -505, -507, -509, -510, -510, -511,
	-511, -511, -510, -510, -509, -507, -505, -503, -501, -499, -496, -492, -489, -485, -481, -477,
	-472, -467, -462, -456, -451, -445, -438, -432, -425, -418, -410, -403, -395, -387, -379, -370,
	-361, -352, -343, -334, -324, -314, -304, -294, -284, -273, -263, -252, -241, -230, -218, -207,
	-196, -184, -172, -160, -148, -136, -124, -112, -100,  -87,  -75,  -63,  -50,  -38,  -25,  -13
};


static const struct { uint32_t step; int32_t gain; } speaker_table[] =
{
	{NOTE_CS6, 200}, {NOTE_D6, 144}, {NOTE_DS6, 114}, {NOTE_E6, 102}, {NOTE_F6, 64},
	{NOTE_FS6,  36}, {NOTE_G6,  29}, {NOTE_GS6,  26}, {NOTE_A6,  19}
};

static int32_t find_speaker_gain(uint32_t step){
	uint32_t i;
	int32_t gain = 1 << SPEAKER_SHIFT;
	for (i=0; i<sizeof(speaker_table)/sizeof(speaker_table[0]) && step >= speaker_table[i].step; i++)
		gain = speaker_table[i].gain;
	return gain;
}


static uint32_t lock_audio(void){
	uint32_t old = __get_PRIMASK();
	__disable_irq();
	return old;
}

static void unlock_audio(uint32_t old){
	__set_PRIMASK(old);
}

static uint32_t compute_samples_per_tick(uint32_t bpm){
	return (SAMPLE_RATE * 60) / (bpm * TICKS_PER_QUARTER);
}

static void start_track(VOICE *v, const NOTE *track, uint32_t len, uint32_t samples_per_tick){
	v->track = track;
	v->len = len;
	v->pos = 0;
	v->samples_per_tick = samples_per_tick;
	v->remaining = 0;
}

// restart all the voices together, so they can not drift from each other
static void load_melody(const MELODY *mel){
	uint32_t i, spt;
	current_melody = mel;
	if (mel == 0) return;
	spt = compute_samples_per_tick(mel->bpm);
	for (i=0; i<MELODY_VOICES; i++)
		start_track(&voices[i], mel->track[i], mel->len[i], spt);
}

/*
 * Sine at the given phase, in [-511, 511] with FRAC_SHIFT fractional bits.
 * The value is interpolated between two samples of the table: taking just the
 * nearest one adds a faint whistle at 4-7 kHz, where the speaker is loud.
 */
static int32_t sine(uint32_t phase){
	uint32_t i = phase >> 24;
	int32_t frac = (phase >> (24 - FRAC_SHIFT)) & ((1 << FRAC_SHIFT) - 1);
	return SinTable[i] * (1 << FRAC_SHIFT) + (SinTable[(i + 1) & 0xFF] - SinTable[i]) * frac;
}

// Next sample of a voice, same format as sine()
static int32_t voice_sample(VOICE *v){
	int32_t value;
	uint32_t gain;

	if (v->remaining == 0){
		if (v->pos >= v->len) return 0;             // track finished -> silence
		v->step = v->track[v->pos].freq;
		v->speaker_gain = find_speaker_gain(v->step);
		v->remaining = v->track[v->pos].duration * v->samples_per_tick;
		v->elapsed = 0;
		v->phase = 0;
		v->pos++;
	}

	gain = FADE_SAMPLES;
	if (v->elapsed < gain) gain = v->elapsed;
	if (v->remaining < gain) gain = v->remaining;

	value = (v->step == REST) ? 0 : (sine(v->phase) * (int32_t)gain) >> FADE_SHIFT;
	value = (value * v->speaker_gain) >> SPEAKER_SHIFT;

	v->phase += v->step;                          // wraps by itself at 2^32
	v->elapsed++;
	v->remaining--;
	return value;
}

// TIMER2 callback, SAMPLE_RATE times per second
static void audio_sample(void){
	uint32_t i;
	int32_t mix = 0;

	LPC_DAC->DACR = next_output << 6;

	if (current_melody != 0){
		// the first voice decides when the song ends
		if (voices[0].remaining == 0 && voices[0].pos >= voices[0].len)
			load_melody(current_melody->next);
	}
	if (current_melody != 0){
		for (i=0; i<MELODY_VOICES; i++)
			mix += voice_sample(&voices[i]) * current_melody->volume[i];
	}
	mix += voice_sample(&effect) * VOLUME_EFFECTS;

	next_output = (uint32_t)(DAC_CENTER + (mix >> (VOLUME_SHIFT + FRAC_SHIFT)));
}

void music_init(void){
	reset_timer(2);
	init_timer_count(2, TIMER_FREQUENCY / SAMPLE_RATE - 1);   // the timer counts from 0 to MR0 included
	NVIC_SetPriority(TIMER2_IRQn, 0);                         // above everything else: a late sample is audible
	tim2_callback = audio_sample;
	enable_timer(2);
}

void playNote(NOTE note){
	uint32_t old = lock_audio();
	effect_note = note;
	start_track(&effect, &effect_note, 1, compute_samples_per_tick(EFFECTS_BPM));
	unlock_audio(old);
}

void start_melody(const MELODY *mel){
	uint32_t old = lock_audio();
	load_melody(mel);
	unlock_audio(old);
}

void stop_melody(void){
	start_melody(0);
}
