#include "button.h"
#include "../led/led.h" 					
#include "../RIT/RIT.h"

// initialize callbacks
static void null(void){};
void (*int0_callback)(void) = null;
void (*key1_callback)(void) = null;
void (*key2_callback)(void) = null;

void EINT0_IRQHandler (void)	  	/* INT0														 */
{		
	int0_callback();
	down0 = 1;
	NVIC_DisableIRQ(EINT0_IRQn);
	LPC_PINCON->PINSEL4 &= ~(1 << 20);
	LPC_SC->EXTINT &= (1 << 0);     /* clear pending interrupt         */
}


void EINT1_IRQHandler (void)	  	/* KEY1														 */
{
	key1_callback();
	down1 = 1;
	NVIC_DisableIRQ(EINT1_IRQn);
	LPC_PINCON->PINSEL4 &= ~(1 << 22);
	LPC_SC->EXTINT &= (1 << 1);     /* clear pending interrupt         */
}

void EINT2_IRQHandler (void)	  	/* KEY2														 */
{
	key2_callback();
	down2 = 1;
	NVIC_DisableIRQ(EINT2_IRQn);
	LPC_PINCON->PINSEL4 &= ~(1 << 24);
  LPC_SC->EXTINT &= (1 << 2);     /* clear pending interrupt         */    
}


