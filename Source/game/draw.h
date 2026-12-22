#ifndef DRAW_H
#define DRAW_H

#include "../GLCD/GLCD.h"
#include "../timer/timer.h"

// colours
#define bk_color DarkGrey
#define field_color Black
#define external_edge_field Purple
#define internal_edge_field Cyan
#define char_color White

// block
#define dim_block 14

// compile-time functions
#define offset_field(xSectDim,IntSectDim) ((xSectDim) + (IntSectDim) + 1)   // compute offset for field coord


// FIELD struct contains info to guide the print of display in a certain way
typedef struct {
	uint16_t x0, y0, // start drawing coords
		x, y, // drawable area
		xMax, yMax, // limits of playable area
		ExSectDim, // dimension of bkcolor section (external edge)
		IntSectDim; // dimension of cyan section (internal edge)
} FIELD;
extern FIELD play_field, high_score_field, current_score_field, cleared_line_field, command_field;

// BOX TEXT contains a map to facilitate proper printing text
typedef struct {
	uint16_t x0, y0,  // coords start of box text
					xmax, ymax,
					buffer_xmax, buffer_ymax;  
} BOX_TEXT;
extern BOX_TEXT high_score_box, current_score_box, cleared_line_box, info_box, command_box;

// FIELD functions
void init_field(FIELD *pf, BOX_TEXT *pbt, uint16_t x0, uint16_t y0, uint16_t xMax, uint16_t yMax, uint16_t ExSectDim, uint16_t IntSectDim);
void clear_field(FIELD field);

// BOX TEXT functions
void print_score(BOX_TEXT bt, uint32_t num);
void print_center_str(BOX_TEXT bt, uint8_t line, char *str); // print a centered str on avaibles line (after settled a starting line)
void clear_line_box(BOX_TEXT bt, uint8_t line);

// drawing functions
void draw_cornice(uint16_t x0, uint16_t y0, uint16_t x1, uint16_t y1, uint8_t thick, uint16_t color);
void draw_raw_block(uint16_t x0, uint16_t y0, uint16_t x1, uint16_t y1, uint16_t color); // (x0,y0) are RAW coordinates of block
void display_field(FIELD field);


void print_game_env(void);


#endif