#include "game.h"

static void null(void){};
LFSR rand_tetro, lfsr_8bit;

void game_loop(void){
	LFSRinit(&lfsr_8bit, 255);
	LFSRinit(&rand_tetro, NTETROMINO);
	falling = 0;
	active = 0;
	current_score = 0;
	new_game = 1;
	old_speed = 1;
	key1_callback = change_game_state;
	while(1){
		if (falling == 0 && active == 1){
			if (spawn_tetromino(lfsr_step(&rand_tetro))){
				game_over();
			}
		}
		else{
			// the generators never stop: the numbers depend on when the player presses the buttons
			lfsr_step(&rand_tetro);
			lfsr_step(&lfsr_8bit);
		}
	}
}



void change_game_state(void){
	
	active = (active + 1) % 2;
	
	if (active == 0){
		// disable all timer
		disable_timer(0);
		disable_timer(1);
		key2_callback = null;
		print_center_str(command_box, 0, "Press\nKEY1\nto start");
	}
	else{
		if (new_game == 1){
			new_game = 0;
			clear_field(command_field);
			clear_field(play_field);
#if !NO_MUSIC
			start_melody(&backgrd_melody);    // it keeps playing during the pause
#endif
		}
		key2_callback = instant_fall;
		print_center_str(command_box, 0, "Press\nKEY1\nto pause");
		enable_timer(0);
		if (slowing) enable_timer(1);	// only if there is a slow down to finish
	}
	
}


void game_over(void){
	tim0_callback = null;
	key2_callback = null;
	if (slowing) end_slowdown();	// a new game starts at normal speed
	stop_melody();
#if !NO_MUSIC
	start_melody(&gameover_melody);
#endif
	active = 0;
	new_game = 1;
	if (current_score > high_score)
		high_score = current_score;
	current_score = 0;
	print_score(current_score_box, 0);
	print_score(cleared_line_box, 0);
	print_score(high_score_box, high_score);
	flush_all_buffer();
	clear_field(command_field);
	print_center_str(command_box, 0, "Press\nKEY1 to\nREstart");
	clear_field(play_field);
	print_center_str(info_box, 8, "!! GAME OVER !!");
}

