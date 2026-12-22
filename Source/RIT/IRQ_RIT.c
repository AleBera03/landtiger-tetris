/*********************************************************************************************************
**--------------File Info---------------------------------------------------------------------------------
** File name:           IRQ_RIT.c
** Last modified Date:  2014-09-25
** Last Version:        V1.00
** Descriptions:        functions to manage T0 and T1 interrupts
** Correlated files:    RIT.h
**--------------------------------------------------------------------------------------------------------
*********************************************************************************************************/
#include "RIT.h"
#include "../joystick/joystick.h"
#include "../adc/adc.h"
#include "../game/phy.h"

unsigned int down0 = 0;
unsigned int down1 = 0;
unsigned int down2 = 0;
unsigned int selectUP = 0;
unsigned int selectDOWN = 0;
unsigned int selectLEFT = 0;
unsigned int selectRIGHT = 0;
unsigned int selectSEL = 0;

/******************************************************************************
** Function name:		RIT_IRQHandler
**
** Descriptions:		REPETITIVE INTERRUPT TIMER handler
**
** parameters:			None
** Returned value:		None
**
******************************************************************************/

void RIT_IRQHandler (void)
{	
	// polling int0
	if (down0 != 0){
		if((LPC_GPIO2->FIOPIN & (1<<10)) == 0){
			down0++;
			switch(down0){
				default:
					break;
			}
		}
		else {
			down0 = 0;
			NVIC_EnableIRQ(EINT0_IRQn);							
			LPC_PINCON->PINSEL4    |= (1 << 20);
		}
	}
	// polling key1
	if (down1 != 0){
		if((LPC_GPIO2->FIOPIN & (1<<11)) == 0){
			down1++;
			switch(down1){
				default:
					break;
			}
		}
		else {
			down1 = 0;
			NVIC_EnableIRQ(EINT1_IRQn);							
			LPC_PINCON->PINSEL4    |= (1 << 22);
		}
	}
	// polling key2
	if (down2 != 0){
		if((LPC_GPIO2->FIOPIN & (1<<12)) == 0){
			down2++;
			switch(down2){
				default:
					break;
			}
		}
		else {
			down2 = 0;
			NVIC_EnableIRQ(EINT2_IRQn);							
			LPC_PINCON->PINSEL4    |= (1 << 24);
		}
	}
	
	// polling joystick up
	if((LPC_GPIO1->FIOPIN & (1<<29)) == 0){
		selectUP++;
		if ( falling && active &&  selectUP == 1 ) rotate();
	}
	else {
		selectUP = 0;
	}
	
	// polling joystick down
	if((LPC_GPIO1->FIOPIN & (1<<26)) == 0){
		selectDOWN++;
		if (falling && active && speed == old_speed && selectDOWN > 4){
			double_speed();
		}
	}
	else {
		selectDOWN = 0;
		if ( falling && active && speed == (old_speed*2) ){
			restore_speed();
		}
	}
	
	// polling joystick left
	if((LPC_GPIO1->FIOPIN & (1<<27)) == 0){
		selectLEFT++;
		if (falling && active && selectLEFT == 1) traslate(-1);
	}
	else {
		selectLEFT = 0;
	}
	
	// polling joystick right
	if((LPC_GPIO1->FIOPIN & (1<<28)) == 0){
		selectRIGHT++;
		if (falling && active && selectRIGHT == 1) traslate(1);
	}
	else {
		selectRIGHT = 0;
	}
	
	// polling joystick sel
	if((LPC_GPIO1->FIOPIN & (1<<25)) == 0){
		selectSEL++;
	}
	else {
		selectSEL = 0;
	}
	
	
	// adc management
	ADC_start_conversion();
	
  LPC_RIT->RICTRL |= 0x1;	/* clear interrupt flag */
	
  return;
}

/******************************************************************************
**                            End Of File
******************************************************************************/
