#include "powerup.h"
#include "draw.h"

LFSR lfsr_powerup;
int COUNTERclearhalf=0, COUNTERslowdown=0;
volatile uint8_t slowing = 0;		// 1 while the slow down is active
static uint8_t normal_speed;		// speed to go back to when it ends


void push_powerup(uint16_t color){
	switch (color){
		case Brown:
			COUNTERclearhalf++;
			break;
		case DarkGreen:
			COUNTERslowdown = 1;
			break;
		default:
			break;
	}
}


void pop_powerup(void){
	
	while (COUNTERclearhalf > 0){
		COUNTERclearhalf--;
		clear_half_effect();
	}
	
	if (COUNTERslowdown && slowing == 0){
		slow_down_effect();
	}
	
}

void clear_half_effect(void){
	update_score(clear_half_lines(), 0);
}


void end_slowdown(void){
	disable_timer(1);
	slowing = 0;
	COUNTERslowdown = 0;
	set_speed(normal_speed);
	NVIC_EnableIRQ(ADC_IRQn);		// from now on the potentiometer counts again
}


void slow_down_effect(void){
	if (old_speed <= 1){		// already at the minimum speed, no effect
		COUNTERslowdown = 0;
		return;
	}
	slowing = 1;
	normal_speed = old_speed;
	NVIC_DisableIRQ(ADC_IRQn);
	set_speed(1);
	reset_timer(1);
	init_timer_sec(1, 15, 0);
	tim1_callback = end_slowdown;
	enable_timer(1);
}
