#include "phy.h"


static TETROMINO gbl_tetromino;
static POINT old_points[NBLOCK];  // actual points, already shifted by old positions
volatile uint8_t falling, active, speed, old_speed, new_game;	// shared between main and the interrupts
static uint8_t lock;
static uint32_t total_cleared_lines;
static uint32_t cl_5, cl_10;		// lines cleared since the last powerup / malus
uint32_t high_score, current_score;

// tim0 dump
static uint32_t tim0_tc;


// sound effects
static NOTE movement_note = {
	NOTE_E5, time_32nd
};
static NOTE collision_note = {
	NOTE_G5, time_32nd
};
static NOTE wrong_mov_note = {
	NOTE_C5, time_8th
};


const TETROMINO tetro_table[NTETROMINO] = {
	{
		{
			{{ 0, 0 },{ 1, 0 },{ 2, 0 },{ 3, 0 }}, // 0 deg
			{{ 0, 0 },{ 0, 1 },{ 0, 2 },{ 0, 3 }}, // 90 deg 
			{{ 0, 0 },{ -1, 0 },{ -2, 0 },{ -3, 0 }}, // 180 deg 
			{{ 0, 0 },{ 0, -1 },{ 0, -2 },{ 0, -3 }} // 270 deg 
		},
		0, 0, 0, Cyan
	},
	{
		{
			{{ 0, 0 },{ 1, 0 },{ 0, 1 },{ 1, 1 }}, // 0 deg
			{{ 0, 0 },{ 1, 0 },{ 0, 1 },{ 1, 1 }}, // 90 deg 
			{{ 0, 0 },{ 1, 0 },{ 0, 1 },{ 1, 1 }}, // 180 deg 
			{{ 0, 0 },{ 1, 0 },{ 0, 1 },{ 1, 1 }} // 270 deg 
		},
		0, 0, 0, Yellow
	},
	{
		{
			{{ 0, 0 },{ 1, 0 },{ 2, 0 },{ 1, 1 }}, // 0 deg
			{{ 1, 0 },{ 0, 1 },{ 1, 1 },{ 1, 2 }}, // 90 deg 
			{{ 1, 0 },{ 0, 1 },{ 1, 1 },{ 2, 1 }}, // 180 deg 
			{{ 0, 0 },{ 0, 1 },{ 1, 1 },{ 0, 2 }} // 270 deg 
		},
		0, 0, 0, Purple
	},
	{
		{
			{{ 1, 0 },{ 1, 1 },{ 1, 2 },{ 0, 2 }}, // 0 deg
			{{ 0, 0 },{ 0, 1 },{ 1, 1 },{ 2, 1 }}, // 90 deg 
			{{ 0, 0 },{ 1, 0 },{ 0, 1 },{ 0, 2 }}, // 180 deg 
			{{ 0, 0 },{ 1, 0 },{ 2, 0 },{ 2, 1 }} // 270 deg 
		},
		0, 0, 0, Blue
	},
	{
		{
			{{ 0, 0 },{ 0, 1 },{ 0, 2 },{ 1, 2 }}, // 0 deg
			{{ 0, 0 },{ 1, 0 },{ 2, 0 },{ 0, 1 }}, // 90 deg 
			{{ 0, 0 },{ 1, 0 },{ 1, 1 },{ 1, 2 }}, // 180 deg 
			{{ 0, 1 },{ 1, 1 },{ 2, 0 },{ 2, 1 }} // 270 deg 
		},
		0, 0, 0, Orange
	},
	{
		{
			{{ 1, 0 },{ 2, 0 },{ 0, 1 },{ 1, 1 }}, // 0 deg
			{{ 0, 0 },{ 0, 1 },{ 1, 1 },{ 1, 2 }}, // 90 deg 
			{{ 1, 0 },{ 2, 0 },{ 0, 1 },{ 1, 1 }}, // 180 deg 
			{{ 0, 0 },{ 0, 1 },{ 1, 1 },{ 1, 2 }} // 270 deg 
		},
		0, 0, 0, Green
	},
	{
		{
			{{ 0, 0 },{ 1, 0 },{ 1, 1 },{ 2, 1 }}, // 0 deg
			{{ 0, 1 },{ 0, 2 },{ 1, 0 },{ 1, 1 }}, // 90 deg 
			{{ 0, 0 },{ 1, 0 },{ 1, 1 },{ 2, 1 }}, // 180 deg 
			{{ 0, 1 },{ 0, 2 },{ 1, 0 },{ 1, 1 }} // 270 deg 
		},
		0, 0, 0, Red
	}
};

static uint16_t play_buffer[PLAY_XMAX][PLAY_YMAX] = {0};
static volatile uint8_t overflow = 0;		// 1 when the malus has pushed the blocks over the top

static __attribute__((always_inline)) uint16_t trans_coord(uint16_t start, int coord, int pos){
	uint16_t res;
	res = start + (coord + pos) * dim_block;
	return res;
}

static __attribute__((always_inline)) void flush_old_points(){
	uint8_t b, rot;
	int Xold, Yold;
	rot = gbl_tetromino.rot;
	for (b=0; b<NBLOCK; b++){
		Xold = gbl_tetromino.coords[rot][b].x + gbl_tetromino.px;
		Yold = gbl_tetromino.coords[rot][b].y + gbl_tetromino.py;
		old_points[b].x = Xold;
		old_points[b].y = Yold;
		play_buffer[Xold][Yold] = 0;
	}
}

void flush_all_buffer(void){
	uint8_t i,j;
	for (i=0; i<PLAY_XMAX; i++){
		for (j=0; j<PLAY_YMAX; j++){
			play_buffer[i][j] = 0;
		}
	}
}


static __attribute__((always_inline)) void rewrite_old_points(){
	uint8_t b;
	for (b=0; b<NBLOCK; b++){
		play_buffer[old_points[b].x][old_points[b].y] = gbl_tetromino.color;
	}
}


static __attribute__((always_inline)) void delete_remaining(void)
{
    uint8_t i, j;
    uint8_t found;
    uint8_t rot = gbl_tetromino.rot;
    int Xnew, Ynew, Xraw, Yraw;
    POINT newp;

    for (i = 0; i < NBLOCK; i++) {
			found = 0;

			for (j = 0; j < NBLOCK; j++) {
				Xnew = gbl_tetromino.coords[rot][j].x + gbl_tetromino.px;
				Ynew = gbl_tetromino.coords[rot][j].y + gbl_tetromino.py;

				if ((Xnew == old_points[i].x) && (Ynew == old_points[i].y)) {
						found = 1;
						break;
				}
			}

			if (!found) {
				Xraw = trans_coord(play_field.x, old_points[i].x, 0);
				Yraw = trans_coord(play_field.y, old_points[i].y, 0);
				draw_raw_block(
						Xraw, Yraw,
						Xraw + dim_block - 1,
						Yraw + dim_block - 1,
						field_color
				);
			}
    }
}

/*
* 0: no collision
* 1: collision with another tetromino or field's bottom
* 2: collision with lateral barrier
*/
static __attribute__((always_inline)) int detect_collision(int ldx, int ldy, uint8_t rot)
{
	uint8_t b;
	int Xnew, Ynew;
	for (b = 0; b < NBLOCK; b++) {
			Xnew = gbl_tetromino.coords[rot][b].x + gbl_tetromino.px + ldx;
			Ynew = gbl_tetromino.coords[rot][b].y + gbl_tetromino.py + ldy;
			
			if (Xnew < 0 || Xnew >= PLAY_XMAX || Ynew < 0)
					return 2;

			if (Ynew >= PLAY_YMAX)
					return 1;

			if (play_buffer[Xnew][Ynew] != 0)
					return 1;
	}
	return 0;
}

static __attribute__((always_inline)) uint32_t map_lockdelays(uint8_t speed){
	return (5 - 4*(speed - 1) / 9);
}


static __attribute__((always_inline)) void end_fall(void){
	disable_timer(0);
	lock = 1;
	tim0_tc = LPC_TIM0->TC;
	reset_timer(0);		// the lock delay always starts from zero (TC could already be over the new MR0)
	change_sec(0, map_lockdelays(speed), -1);
	tim0_callback = lock_delay;
	enable_timer(0);
}

static __attribute__((always_inline)) void render_buffer(void){
	int X, Y;
	uint16_t Xraw, Yraw;
	for (Y=0; Y<PLAY_YMAX; Y++){
		for (X=0; X<PLAY_XMAX; X++){
			Xraw = trans_coord(play_field.x, X, 0);
			Yraw = trans_coord(play_field.y, Y, 0);
			draw_raw_block(Xraw, Yraw, Xraw + dim_block - 1, Yraw + dim_block - 1, play_buffer[X][Y]);
		}
	}
}

// after some lines have been cleared: shift down the lines above, each one as a
// whole (holes included), so that no empty line is left between lines with blocks
static __attribute__((always_inline)) void drop_all(void){
	int X, Y, Ynew;
	uint8_t found;
	
	Ynew = PLAY_YMAX - 1;		// where the next line with blocks has to go
	for (Y = PLAY_YMAX - 1; Y>=0; Y--){
		found = 0;
		for (X=0; X<PLAY_XMAX; X++){
			if (play_buffer[X][Y] != 0) found = 1;
		}
		if (found == 0) continue;
		
		if (Ynew != Y){
			for (X=0; X<PLAY_XMAX; X++){
				play_buffer[X][Ynew] = play_buffer[X][Y];
				play_buffer[X][Y] = 0;
			}
		}
		Ynew--;
	}
	
	render_buffer();
}


uint8_t goup_all(int shift){
	
	int X, Y;
	uint16_t Xraw, Yraw, color;
	
	if (shift < 1) return 0;
	
	// checks first line
	for (X=0; X<PLAY_XMAX; X++){
		if (play_buffer[X][shift-1] != 0) return 1;
	}
	
	// shift all blocks within buffer
	for (Y=1; Y<PLAY_YMAX; Y++){
		for (X=0; X<PLAY_XMAX; X++){
			color = play_buffer[X][Y];
			play_buffer[X][Y] = 0;
			play_buffer[X][Y-1] = color;
		}
	}
	
	// render all
	render_buffer();
	
	return 0;
}

// malus
static __attribute__((always_inline)) void rand_malus(void){
	uint16_t Xraw, Yraw;
	uint8_t X, bitmap[PLAY_XMAX] = {0}, cnt = 0, rand;
	
	while (cnt < 7){
		rand = lfsr_step(&lfsr_8bit);
		rand = rand%10;
		if (bitmap[rand] == 0){
			bitmap[rand] = 1;
			cnt++;
		}
	}
	
	for (X=0; X<PLAY_XMAX; X++){
		if (bitmap[X]){
			Xraw = trans_coord(play_field.x, X, 0);
			Yraw = trans_coord(play_field.y, PLAY_YMAX-1, 0);
			draw_raw_block(Xraw, Yraw, Xraw + dim_block - 1, Yraw + dim_block -1, DarkGrey);
			play_buffer[X][PLAY_YMAX-1] = DarkGrey;
		}
	}
	
}


void drawpowerup(uint8_t X, uint8_t Y, uint8_t pu){
	uint16_t Xraw, Yraw;
	Xraw = trans_coord(play_field.x, X, 0);
	Yraw = trans_coord(play_field.y, Y, 0);
	switch (pu){
		case 0:
			draw_raw_block(Xraw, Yraw, Xraw + dim_block - 1, Yraw + dim_block -1, Brown);
			play_buffer[X][Y] = Brown;
			break;
		case 1:
			draw_raw_block(Xraw, Yraw, Xraw + dim_block - 1, Yraw + dim_block -1, DarkGreen);
			play_buffer[X][Y] = DarkGreen;
			break;
		default:
			break;
	}
}


// replaces a random block of the lowest line that has some with a random powerup
// returns 0 if there is no block to replace
uint8_t genpowerup(void){

	int X, Y;
	uint8_t cnt, pick;
	
	for (Y=PLAY_YMAX-1; Y>=0; Y--){
		// count the blocks of this line that can be replaced
		cnt = 0;
		for (X=0; X<PLAY_XMAX; X++){
			if (play_buffer[X][Y] == DarkGrey) cnt++;
		}
		if (cnt == 0) continue;
		
		// choose one of them
		pick = lfsr_step(&lfsr_8bit) % cnt;
		for (X=0; X<PLAY_XMAX; X++){
			if (play_buffer[X][Y] != DarkGrey) continue;
			if (pick == 0) break;
			pick--;
		}
		
		drawpowerup(X, Y, lfsr_step(&lfsr_8bit) % 2);
		LFSRchangeseed(&lfsr_8bit);
		return 1;
	}
	
	return 0;
}

void clear_line(int Y){
	int X;
	uint16_t Xraw, Yraw;
	for (X=0; X<PLAY_XMAX; X++){
		if (play_buffer[X][Y] == Brown || play_buffer[X][Y] == DarkGreen){
			push_powerup(play_buffer[X][Y]);
		}
		play_buffer[X][Y] = 0;
	}
}

uint8_t tetro_lines(void){

	uint8_t b, rot, cnt, found, min_line;
	int X, Y;
	min_line = PLAY_YMAX;
	rot = gbl_tetromino.rot;
	
	// retrieve range [min_line, max_line]
	for (b=0; b<NBLOCK; b++){
		Y = gbl_tetromino.coords[rot][b].y + gbl_tetromino.py;
		if (Y < min_line)
			min_line = Y;
	}
	
	// count cleared lines
	cnt = 0;
	for (Y = min_line; Y < PLAY_YMAX; Y++){
		found = 0;
		for (X=0; X<PLAY_XMAX; X++){
			if (play_buffer[X][Y] == 0){
				found = 1;
			}
		}
		if (found == 0){
			cnt++;
			clear_line(Y);
		}
	}
	if (cnt == 0) return cnt;
	
	
	// drop all
	drop_all();
	
	return cnt;
}

static uint8_t tetris = 0;
void update_score(uint8_t lines, uint8_t tetro_placed){

	cl_5 += lines;
	cl_10 += lines;
	total_cleared_lines += lines;
	if (tetro_placed == 1){
		current_score += 10;
		current_score += 100*(lines==4 ? 6 : lines);
	}
	else{
		current_score += (lines/4)*600;
		current_score += (lines%4)*100;
	}
	
	if (lines == 4 && tetro_placed){
		tetris = 1;
		clear_field(cleared_line_field);
		print_center_str(cleared_line_box, 0, "\nTETRIS\n");
	}
	else{
		if (tetris){
			clear_field(cleared_line_field);
			print_center_str(cleared_line_box, 0, "Cleared\nLines");
			tetris = 0;
		}
	}
	print_score(cleared_line_box, total_cleared_lines);
	print_score(current_score_box, current_score);
	
	
	// old value: 5
	if (tetro_placed && cl_5 >= 5){
		if (genpowerup()) cl_5 -= 5;		// empty field: try again with the next tetromino
	}
	pop_powerup();
	
	// old value: 10
	if (tetro_placed && cl_10 >= 10){
		cl_10 -= 10;
		if (goup_all(1)) overflow = 1;		// game lost, see spawn_tetromino
		else rand_malus();
	}
	
}

void reset_lines(void){
	total_cleared_lines = 0;
	cl_5 = 0;
	cl_10 = 0;
	tetris = 0;
	clear_field(cleared_line_field);		// it could still show TETRIS
	print_center_str(cleared_line_box, 0, "Cleared\nLines");
	print_score(cleared_line_box, 0);
}


uint8_t clear_half_lines(void){
	uint8_t found;
	int X, Y, cnt, cleared;
	
	// count non null lines
	cnt = 0;
	for (Y = PLAY_YMAX-1; Y>=0; Y--){
		found = 0;
		for (X=0; X<PLAY_XMAX; X++){
			if (play_buffer[X][Y] != 0){
				found = 1;
				cnt++;
				break;
			}
		}
		if (found == 0) break;
	}
	
	Y = PLAY_YMAX-1;
	cleared = cnt/2;
	for (cnt = cleared; cnt > 0; cnt--){
		clear_line(Y--);
	}
	
	// drop all
	drop_all();
	
	return cleared;
	
}


void draw_tetromino(uint8_t collided){
	uint8_t b, rot, i, j, found;
	uint16_t Xraw, Yraw, color;
	rot = gbl_tetromino.rot;
	color = collided ? DarkGrey : gbl_tetromino.color;
	for (b=0; b<NBLOCK; b++){
		play_buffer[gbl_tetromino.coords[rot][b].x + gbl_tetromino.px][gbl_tetromino.coords[rot][b].y + gbl_tetromino.py] = color;
		Xraw = trans_coord(play_field.x, gbl_tetromino.coords[rot][b].x, gbl_tetromino.px);
		Yraw = trans_coord(play_field.y, gbl_tetromino.coords[rot][b].y, gbl_tetromino.py);
		draw_raw_block(Xraw, Yraw, Xraw + dim_block - 1, Yraw + dim_block - 1, color);
	}
}

uint8_t spawn_tetromino(uint8_t tetr_num){
	
	// the malus did not fit in the field: game over
	if (overflow){
		overflow = 0;
		return 1;
	}
	
	gbl_tetromino = tetro_table[tetr_num];
	speed = old_speed;
	gbl_tetromino.px = 4;
	gbl_tetromino.py = 0;
	
	// detect collision of next position
	if (detect_collision(0, 1, gbl_tetromino.rot)){
		// detect collision for gameover
		if (detect_collision(0, 0, gbl_tetromino.rot) == 0)
			draw_tetromino(1);
		// game over
		return 1;
	}
	else{
		draw_tetromino(0);
	}
	
	lock = 0;
	falling = 1;
	reset_timer(0);
	init_timer_count(0, TIMER_FREQUENCY/speed);
	tim0_callback = fall;
	key2_callback = instant_fall;
	enable_timer(0);
	
	return 0;
}

void traslate(int ldx){
	
	flush_old_points();
	
	if (detect_collision(ldx, 0, gbl_tetromino.rot) == 0){
		gbl_tetromino.px += ldx;
		if (detect_collision(0, 1, gbl_tetromino.rot) == 1  &&  lock == 0){
			end_fall();
		}
	}
	else{
		rewrite_old_points();
		playNote(wrong_mov_note);
		return;
	}
	
	playNote(movement_note);
	draw_tetromino(0);
	delete_remaining();
	
}

void fall(void){
	
	flush_old_points();

	gbl_tetromino.py++;

	// check collision of next position
	if (detect_collision(0, 1, gbl_tetromino.rot) == 1){
		end_fall();
	}
	
	draw_tetromino(0);
	delete_remaining();
	
}


void instant_fall(void){
	flush_old_points();
	
	while( detect_collision(0, 1, gbl_tetromino.rot) == 0 ){
		gbl_tetromino.py++;
	}
	
	disable_timer(0);
	reset_timer(0);
	falling = 0;
	
	playNote(collision_note);
	draw_tetromino(1);
	delete_remaining();
	
	update_score(tetro_lines(), 1);
}


void rotate(void){
	uint8_t rot;
	rot = gbl_tetromino.rot + 1;
	if (rot == 4) rot = 0;

	flush_old_points();
		
	if (detect_collision(0, 0, rot) == 0){
		gbl_tetromino.rot = rot;
		if (detect_collision(0, 1, gbl_tetromino.rot) == 1  &&  lock == 0){
			end_fall();
		}
	}
	else{
		rewrite_old_points();
		playNote(wrong_mov_note);
		return;
	}
	
	playNote(movement_note);
	draw_tetromino(0);
	delete_remaining();
	
}


void lock_delay(void){

	uint8_t coll;
	uint32_t period;
	flush_old_points();
	coll = detect_collision(0, 1, gbl_tetromino.rot);
	switch (coll){
		case 1:
			falling = 0;
			draw_tetromino(1);
			playNote(collision_note);
			update_score(tetro_lines(), 1);
			break;
		case 2:
			rewrite_old_points();
			break;
		default:
			enable_timer(0);
			rewrite_old_points();
			break;
	}
	
	disable_timer(0);
	period = TIMER_FREQUENCY/speed;
	if (tim0_tc >= period) tim0_tc = period - 1;
	LPC_TIM0->TC = tim0_tc;
	tim0_callback = fall;
	change_count(0, period);
	enable_timer(0);
	lock = 0;
	
}


// change the base speed
void set_speed(uint8_t new_speed){

	speed = (speed == old_speed*2) ? new_speed*2 : new_speed; // keep the soft drop
	old_speed = new_speed;
	
	// during the lock delay TIMER0 is busy
	// lock_delay will use the new speed
	if (falling && lock == 0){
		disable_timer(0);
		reset_timer(0);
		change_count(0, TIMER_FREQUENCY/speed);
		enable_timer(0);
	}
	
}

void double_speed(void){

	disable_timer(0);
	reset_timer(0);
	speed = old_speed * 2;
	change_count(0, TIMER_FREQUENCY/speed);
	enable_timer(0);
	
}

void restore_speed(void){
	
	change_count(0, TIMER_FREQUENCY/old_speed);
	speed = old_speed;
	
}