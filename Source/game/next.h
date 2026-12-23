#ifndef NEXT_H
#define NEXT_H

#include "LPC17xx.h"

typedef struct{
	uint32_t current_state;
	uint8_t rand_max;
} LFSR;

void LFSRinit(LFSR *plfsr, uint8_t rand_max);
void LFSRchangeseed(LFSR *plfsr);
uint8_t lfsr_step(LFSR *plfsr);

extern LFSR rand_tetro, lfsr_8bit;


#endif