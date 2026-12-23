#ifndef POWERUP_H
#define POWERUP_H

#include "next.h"
#include "phy.h"

// queue of powerup effects (only clearing lines, speed effects within 15 secs are all uneffective)
void push_powerup(uint16_t color);
void pop_powerup(void);

void gen_rand_powerup(uint8_t X, uint8_t Y); // field coords (NOT raw)

// finals pop function
void clear_half_effect(void);
void slow_down_effect(void);
void end_slowdown(void);

extern volatile uint8_t slowing;


#endif