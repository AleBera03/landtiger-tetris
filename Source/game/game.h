#ifndef GAME_H
#define GAME_H

#include "draw.h"
#include "phy.h"
#include "next.h"
#include "powerup.h"
#include "../music/music.h"

void game_loop(void);
void change_game_state(void);
void game_over(void);


#endif