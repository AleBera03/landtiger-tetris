#include "powerup.h"
#include "draw.h"

LFSR lfsr_powerup;
int COUNTERclearhalf=0, COUNTERslowdown=0, slowing;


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
	old_speed *= 2;
	if (speed == old_speed){
		speed = old_speed*2;
	}
	else{
		speed = old_speed;
	}
	NVIC_EnableIRQ(ADC_IRQn);
}


void slow_down_effect(void){
	reset_timer(1);
	slowing = 1;
	init_timer_sec(1, 15, 0);
	if (old_speed > 1){
		if (speed == old_speed){
			old_speed /= 2;
			speed = old_speed;
		}
		else{
			old_speed /= 2;
		}
	}
	tim1_callback = end_slowdown;
	NVIC_DisableIRQ(ADC_IRQn);
	enable_timer(1);
}