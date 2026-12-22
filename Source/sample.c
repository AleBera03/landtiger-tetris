/*----------------------------------------------------------------------------
 * Name:    sample.c
 * Purpose: 
 * 	definitive template
 * Note(s): this version supports the LANDTIGER Emulator
 * Author: 	Paolo BERNARDI - PoliTO - last modified 15/12/2020
 *----------------------------------------------------------------------------
 *
 * This software is supplied "AS IS" without warranties of any kind.
 *
 * Copyright (c) 2017 Politecnico di Torino. All rights reserved.
 *----------------------------------------------------------------------------*/
 
#include "LPC17xx.h"                    /* LPC17xx definitions                */
#include "button_EXINT/button.h"
#include "timer/timer.h"
#include "RIT/RIT.h"
#include "joystick/joystick.h"
#include "adc/adc.h"
#include "music/music.h"
#include "GLCD/GLCD.h" 
#include "game/game.h"

#ifdef SIMULATOR
extern uint8_t ScaleFlag; // <- ScaleFlag needs to visible in order for the emulator to find the symbol (can be placed also inside system_LPC17xx.h but since it is RO, it needs more work)
#endif

/*----------------------------------------------------------------------------
  Main Program
 *----------------------------------------------------------------------------*/


int main (void) {

  // prepare the board
	SystemInit();  												/* System Initialization (i.e., PLL)  */
	joystick_init();											/* Joystick Initialization            */
	ADC_init();														/* ADC Initialization            */
  BUTTON_init();												/* BUTTON Initialization              */
	LCD_Initialization();
	init_RIT(0x4C4B40);										/* 50ms RIT                       		*/
	enable_RIT();													/* RIT enabled												*/
	

	LPC_PINCON->PINSEL1 |= (1<<21);				// Select PIN for P0.26 - AOUT - speaker
	LPC_PINCON->PINSEL1 &= ~(1<<20);
	LPC_GPIO0->FIODIR |= (1<<26);					// Set P0.26 as output
	music_init();													/* audio engine (TIMER2 + DAC)        */
	
	
	// set up all callback function pointers
	
	print_game_env();
	game_loop();
	
	// power-down	mode
	LPC_SC->PCON |= 0x1;							
	LPC_SC->PCON &= 0xFFFFFFFFD;
	
	// wfi loop
  while (1) {                          
		__ASM("wfi");
  }

}
