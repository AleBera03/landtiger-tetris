/*
 * Audio preview on the PC. Calls the TIMER2 handler of the project as the board
 * would do and saves what goes to the DAC in .wav files.
 * It also checks the songs, tracks of equal length and no clipping.
 *
 * For build and run, see preview.ps1
 */

#include <stdio.h>
#include <stdlib.h>
#include "stub/LPC17xx.h"
#include "music/music.h"
#include "timer/timer.h"

FAKE_TIM fake_tim[4];
FAKE_DAC fake_dac;

static int errors = 0;

static void put(FILE *f, uint32_t v, int bytes){
	while (bytes--){ fputc(v & 0xFF, f); v >>= 8; }
}

static uint32_t track_ticks(const MELODY *m, int voice){
	uint32_t i, sum = 0;
	for (i=0; i<m->len[voice]; i++) sum += m->track[voice][i].duration;
	return sum;
}

static void render(const char *name, const MELODY *m, double seconds, int with_effects){
	static const NOTE move = {NOTE_E5, time_32nd};       // same note as movement_note in phy.c
	uint32_t i, n, lo = 1023, hi = 0, t0 = track_ticks(m, 0);
	int v, s, volume = VOLUME_EFFECTS;
	char path[260];
	FILE *f;

	for (v=1; v<MELODY_VOICES; v++)
		if (m->len[v] != 0 && track_ticks(m, v) != t0){       // length 0 = track not used
			printf("ERROR %s: voice %d lasts %u ticks, voice 0 lasts %u\n", name, v, track_ticks(m, v), t0);
			errors++;
		}
	for (v=0; v<MELODY_VOICES; v++) volume += m->volume[v];
	if (volume > 1024){
		printf("ERROR %s: the volume can clip\n", name);
		errors++;
	}

	if (seconds == 0) seconds = t0 * 60.0 / (m->bpm * TICKS_PER_QUARTER);
	n = (uint32_t)(seconds * SAMPLE_RATE);
	snprintf(path, sizeof(path), "%s.wav", name);
	f = fopen(path, "wb");
	if (!f){ perror(path); exit(1); }
	fputs("RIFF", f); put(f, 36 + 2*n, 4); fputs("WAVEfmt ", f); put(f, 16, 4); put(f, 1, 2); put(f, 1, 2);
	put(f, SAMPLE_RATE, 4); put(f, SAMPLE_RATE*2, 4); put(f, 2, 2); put(f, 16, 2); fputs("data", f); put(f, 2*n, 4);

	start_melody(m);
	for (i=0; i<n; i++){
		if (with_effects && i % SAMPLE_RATE == SAMPLE_RATE/2) playNote(move);
		TIMER2_IRQHandler();
		s = (fake_dac.DACR >> 6) & 0x3FF;                 // the 10 bits the DAC really sees
		if ((uint32_t)s < lo) lo = s;
		if ((uint32_t)s > hi) hi = s;
		put(f, (uint32_t)(uint16_t)(int16_t)((s - 512) * 64), 2);
	}
	fclose(f);
	printf("%-24s %6.1f s   DAC %u..%u\n", path, seconds, lo, hi);
}

int main(void){
	music_init();
	render("background", &backgrd_melody, 0, 0);
	render("background_with_effects", &backgrd_melody, 20, 1);
	render("gameover", &gameover_melody, 0, 0);
	return errors != 0;
}
