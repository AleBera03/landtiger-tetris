#include "draw.h"
#include <stdio.h>

FIELD play_field, high_score_field, current_score_field, cleared_line_field, command_field;
BOX_TEXT high_score_box, current_score_box, cleared_line_box, info_box, command_box;
static char buffer_line[30];

void print_center_line(BOX_TEXT bt, uint8_t ccount, uint8_t line);
static __attribute__((always_inline)) void itoa_8cip(uint32_t val){
	static int pos;
	for (pos=7; pos>=0; pos--) {
		buffer_line[pos] = (val % 10) + '0';
		val /= 10;
	}
}
static __attribute__((always_inline)) uint8_t center(uint16_t bt_xmax, uint8_t len){
	return ( bt_xmax - ((len) * 8) ) / 2 ;
}
static __attribute__((always_inline)) uint16_t trans_coord(uint16_t start, int coord, uint8_t dim){
	uint16_t res;
	res = start + (coord * dim );
	return res;
}


void print_game_env(void){
	init_field(&play_field, &info_box, 3, 9, 10*dim_block, 20*dim_block, 5, 5);
	init_field(&high_score_field, &high_score_box, 157, 23, 64, 48, 4, 4);
	init_field(&current_score_field, &current_score_box, 157, 93, 64, 48, 4, 4);
	init_field(&cleared_line_field, &cleared_line_box, 157, 163, 64, 48, 4, 4);
	init_field(&command_field, &command_box, 157, 233, 64, 48, 4, 4);
 	LCD_Clear(bk_color);
	display_field(play_field);
	display_field(high_score_field);
	display_field(current_score_field);
	display_field(cleared_line_field);
	display_field(command_field);
	print_center_str(high_score_box, 0, "High\nScore\n00000000");
	print_center_str(current_score_box, 0, "Current\nScore\n00000000");
	print_center_str(cleared_line_box, 0, "Cleared\nLines\n00000000");
	print_center_str(command_box, 0, "Press\nKEY1\nto start");
}


void init_field(FIELD *pf, BOX_TEXT *pbt, uint16_t x0, uint16_t y0, uint16_t xMax, uint16_t yMax, uint16_t ExSectDim, uint16_t IntSectDim){
	
	uint16_t offset = offset_field(ExSectDim, IntSectDim);
	pf->x0 = x0;
	pf->y0 = y0;
	pf->x = x0+offset;
	pf->y = y0+offset;
	pf->xMax = xMax;
	pf->yMax = yMax;
	pf->ExSectDim = ExSectDim;
	pf->IntSectDim = IntSectDim;
	
	pbt->x0 = pf->x;
	pbt->y0 = pf->y;
	pbt->xmax = xMax;
	pbt->ymax = yMax;
	pbt->buffer_xmax = xMax / 8;
	pbt->buffer_ymax = yMax / 16;
	
}

void clear_field(FIELD field){
	draw_raw_block(field.x, field.y, field.x + field.xMax - 1, field.y  + field.yMax - 1, field_color);
}


void draw_cornice(uint16_t x0, uint16_t y0, uint16_t x1, uint16_t y1, uint8_t thick, uint16_t color){
	uint8_t t;
	for (t=0; t<thick; t++){
		// draw 4 lines
		LCD_DrawLine(x0+t, y0+t, x1-t, y0+t, color);
		LCD_DrawLine(x1-t, y0+t, x1-t, y1-t, color);
		LCD_DrawLine(x0+t, y1-t, x1-t, y1-t, color);
		LCD_DrawLine(x0+t, y0+t, x0+t, y1-t, color);
	}
}

void display_field(FIELD field){
	
	uint16_t offset, x0, y0, x1, y1;
	offset = field.ExSectDim + field.IntSectDim + 1;
	x0 = field.x0;
	y0 = field.y0;
	x1 = x0 + 2*offset + field.xMax - 1;
	y1 = y0 + 2*offset + field.yMax - 1;
	draw_cornice(x0, y0, x1, y1, 1, Black);
	draw_cornice(x0+1, y0+1, x1-1, y1-1, field.ExSectDim, external_edge_field);
	draw_cornice(x0+field.ExSectDim+1, y0+field.ExSectDim+1, x1-field.ExSectDim-1, y1-field.ExSectDim-1, field.IntSectDim, internal_edge_field);
	LCD_DrawLine(x0, y0, x0+offset, y0+offset, Black);
	LCD_DrawLine(x1, y1, x1-offset, y1-offset, Black);
	LCD_DrawLine(x0, y1, x0+offset, y1-offset, Black);
	LCD_DrawLine(x1, y0, x1-offset, y0+offset, Black);
	draw_raw_block(x0+offset, y0+offset, x1-offset, y1-offset, Black);
	
}

void draw_raw_block(uint16_t x0, uint16_t y0, uint16_t x1, uint16_t y1, uint16_t color){
	uint16_t y;
	for (y=y0; y<=y1; y++){
		LCD_DrawHorizLine(x0, y, x1, color);
	}
}

void print_score(BOX_TEXT bt, uint32_t num){
	itoa_8cip(num);
	print_center_line(bt, 7, 2);
}

void print_center_line(BOX_TEXT bt, uint8_t ccount, uint8_t line){
	uint8_t i, offset;
	offset = center(bt.xmax, ccount + 1);
	uint16_t Xpos, Ypos;
	Xpos = bt.x0 + offset;
	Ypos = bt.y0 + line*16;
	for (i=0; i<=ccount; i++){
		PutChar(Xpos, Ypos, buffer_line[i], char_color, field_color);
		Xpos += 8;
	}
}


void print_center_str(BOX_TEXT bt, uint8_t line, char *str){
	
	uint8_t ccount;
	ccount=0;
	static char tmpChar;
	
	while (1) {
		tmpChar = *str++;

		if (tmpChar == '\n' || tmpChar == '\0' || ccount >= bt.xmax) {
				if (ccount > 0) {
						print_center_line(bt, ccount-1, line);
				}
				
				if (tmpChar == '\0')
					break;
				
				ccount = 0;
				line++;
		} 
		else {
			buffer_line[ccount] = tmpChar;
			ccount++;
		}
	}
	
}