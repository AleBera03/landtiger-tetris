#ifndef PHY_H
#define PHY_H

#include "../timer/timer.h"
#include "../button_EXINT/button.h"
#include "draw.h"
#include "next.h"
#include "music/music.h"
#include "powerup.h"


#define NBLOCK 4
#define NTETROMINO 7
#define PLAY_XMAX 10
#define PLAY_YMAX 20

typedef struct {
	int x, y;
} POINT;

typedef struct {
	POINT coords[4][NBLOCK];  	// map the tetromino shape the tetromino into 2d space
	uint8_t rot;
	int px, py;
	uint16_t color;
} TETROMINO;

extern const TETROMINO tetro_table[NTETROMINO];



extern volatile uint8_t falling, active, speed, old_speed, new_game;
extern uint32_t high_score, current_score;


uint8_t goup_all(int shift); // go up all block by shift, returns 1 if they do not fit
void update_score(uint8_t lines, uint8_t tetr_placed);
void reset_lines(void);
uint8_t spawn_tetromino(uint8_t tetr_num);
void clear_line(int Y);
uint8_t clear_half_lines(void);
void traslate(int ldx);
void fall(void);
void instant_fall(void);
void rotate(void);
void lock_delay(void);
void double_speed(void);
void restore_speed(void);
void set_speed(uint8_t new_speed);
void flush_all_buffer(void);

#endif