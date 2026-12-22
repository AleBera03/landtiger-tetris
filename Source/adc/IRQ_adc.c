/*********************************************************************************************************
**--------------File Info---------------------------------------------------------------------------------
** File name:           IRQ_adc.c
** Last modified Date:  20184-12-30
** Last Version:        V1.00
** Descriptions:        functions to manage A/D interrupts
** Correlated files:    adc.h
**--------------------------------------------------------------------------------------------------------       
*********************************************************************************************************/
#include "adc.h"
#include "../game/phy.h"

/*----------------------------------------------------------------------------
  A/D IRQ: Executed when A/D Conversion is ready (signal from ADC peripheral)
 *----------------------------------------------------------------------------*/

uint8_t last_speed_val, speed_val;
unsigned short AD_current;   
unsigned short AD_last = 0xFF;     /* Last converted value               */

void ADC_IRQHandler(void) {
  	
  AD_current = ((LPC_ADC->ADGDR>>4) & 0xFFF);/* Read Conversion Result             */
	
  if(AD_current != AD_last && active){
			// ad_last : AD_max = x : 4 
		  // ad_current : AD_max = x : 4 
		
			speed_val = (AD_current*4)/0xFFF + 1;
			
			if (falling && speed_val != last_speed_val){
				last_speed_val = speed_val;
				speed = speed_val;
				old_speed = speed_val;
				disable_timer(0);
				reset_timer(0);
				change_count(0, TIMER_FREQUENCY/old_speed);
				enable_timer(0);
			}
		
			AD_last = AD_current;
  }
	
}
