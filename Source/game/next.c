#include "next.h"

void LFSRinit(LFSR *plfsr, uint8_t rand_max){
	plfsr->current_state = 1 + ( (LPC_ADC->ADGDR>>4) & 0xFF);
	plfsr->rand_max = rand_max;
}

void LFSRchangeseed(LFSR *plfsr){
	plfsr->current_state = 1 + ( (LPC_ADC->ADGDR>>4) & 0xFF);
}

uint8_t lfsr_step(LFSR *plfsr){
	// Compute the feedback bit = XOR of tap bits (7,5,4,3)
	unsigned char feedback  =
			((plfsr->current_state >> 3) ^
			 (plfsr->current_state >> 4) ^
			 (plfsr->current_state >> 5) ^
			 (plfsr->current_state >> 7)) & 0x01;

	// Compute the next state: shift left, drop MSB, insert feedback at LSB
	unsigned char new_state =
			((plfsr->current_state << 1) & 0xFE) | feedback;
			
	plfsr->current_state = new_state;
	
	return plfsr->current_state % plfsr->rand_max;

}