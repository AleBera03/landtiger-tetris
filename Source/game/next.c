#include "next.h"

// the state must never be 0, otherwise the generator would stay at 0 forever
void LFSRinit(LFSR *plfsr, uint8_t rand_max){
	// rand_max is used to give a different seed to each generator
	plfsr->current_state = ((uint32_t)rand_max << 16) + 1 + ( (LPC_ADC->ADGDR>>4) & 0xFFF);
	plfsr->rand_max = rand_max;
}

void LFSRchangeseed(LFSR *plfsr){
	plfsr->current_state ^= (LPC_ADC->ADGDR>>4) & 0xFFF;
	if (plfsr->current_state == 0) plfsr->current_state = 1;
}

uint8_t lfsr_step(LFSR *plfsr){
	uint8_t i;
	uint32_t state = plfsr->current_state, feedback;
	
	for (i=0; i<8; i++){
		// compute the feedback bit = XOR of tap bits (31,21,1,0)
		feedback = ((state >> 31) ^ (state >> 21) ^ (state >> 1) ^ state) & 0x01;
		state = (state << 1) | feedback;
	}
	plfsr->current_state = state;
	
	return state % plfsr->rand_max;
}
