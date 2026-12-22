/*********************************************************************************************************
**--------------File Info---------------------------------------------------------------------------------
** File name:           lib_timer.h
** Last modified Date:  2014-09-25
** Last Version:        V1.00
** Descriptions:        atomic functions to be used by higher sw levels
** Correlated files:    lib_timer.c, funct_timer.c, IRQ_timer.c
**--------------------------------------------------------------------------------------------------------
*********************************************************************************************************/
#include <timer.h>


// <<< Use Configuration Wizard in Context Menu >>>
// <h> timer0 MCR
//   <e.0> MR0I
//	 <i> 1 Interrupt on MR0: an interrupt is generated when MR0 matches the value in the TC. 0
//	 <i> 0 This interrupt is disabled
//   </e>
//   <e.1> MR0R
//	 <i> 1 Reset on MR0: the TC will be reset if MR0 matches it.
//	 <i> 0 Feature disabled.
//   </e>
//   <e.2> MR0S
//	 <i> 1 Stop on MR0: the TC and PC will be stopped and TCR[0] will be set to 0 if MR0 matches the TC
//	 <i> 0 Feature disabled.
//   </e>
//   <e.3> MR1I
//	 <i> 1 Interrupt on MR1: an interrupt is generated when MR0 matches the value in the TC. 0
//	 <i> 0 This interrupt is disabled
//   </e>
//   <e.4> MR1R
//	 <i> 1 Reset on MR1: the TC will be reset if MR0 matches it.
//	 <i> 0 Feature disabled.
//   </e>
//   <e.5> MR1S
//	 <i> 1 Stop on MR1: the TC and PC will be stopped and TCR[1] will be set to 0 if MR1 matches the TC
//	 <i> 0 Feature disabled.
//   </e>
//   <e.6> MR2I
//	 <i> 1 Interrupt on MR2: an interrupt is generated when MR2 matches the value in the TC.
//	 <i> 0 This interrupt is disabled
//   </e>
//   <e.7> MR2R
//	 <i> 1 Reset on MR2: the TC will be reset if MR2 matches it.
//	 <i> 0 Feature disabled.
//   </e>
//   <e.8> MR2S
//	 <i> 1 Stop on MR2: the TC and PC will be stopped and TCR[2] will be set to 0 if MR2 matches the TC
//	 <i> 0 Feature disabled.
//   </e>
//   <e.9> MR3I
//	 <i> 1 Interrupt on MR3: an interrupt is generated when MR3 matches the value in the TC.
//	 <i> 0 This interrupt is disabled
//   </e>
//   <e.10> MR3R
//	 <i> 1 Reset on MR3: the TC will be reset if MR3 matches it.
//	 <i> 0 Feature disabled.
//   </e>
//   <e.11> MR3S
//	 <i> 1 Stop on MR3: the TC and PC will be stopped and TCR[3] will be set to 0 if MR3 matches the TC
//	 <i> 0 Feature disabled.
//   </e>
unsigned int mcr0_bin = 3;
// </h>
// <h> timer1 MCR
//   <e.0> MR0I
//	 <i> 1 Interrupt on MR0: an interrupt is generated when MR0 matches the value in the TC. 0
//	 <i> 0 This interrupt is disabled
//   </e>
//   <e.1> MR0R
//	 <i> 1 Reset on MR0: the TC will be reset if MR0 matches it.
//	 <i> 0 Feature disabled.
//   </e>
//   <e.2> MR0S
//	 <i> 1 Stop on MR0: the TC and PC will be stopped and TCR[0] will be set to 0 if MR0 matches the TC
//	 <i> 0 Feature disabled.
//   </e>
//   <e.3> MR1I
//	 <i> 1 Interrupt on MR1: an interrupt is generated when MR0 matches the value in the TC. 0
//	 <i> 0 This interrupt is disabled
//   </e>
//   <e.4> MR1R
//	 <i> 1 Reset on MR1: the TC will be reset if MR0 matches it.
//	 <i> 0 Feature disabled.
//   </e>
//   <e.5> MR1S
//	 <i> 1 Stop on MR1: the TC and PC will be stopped and TCR[1] will be set to 0 if MR1 matches the TC
//	 <i> 0 Feature disabled.
//   </e>
//   <e.6> MR2I
//	 <i> 1 Interrupt on MR2: an interrupt is generated when MR2 matches the value in the TC.
//	 <i> 0 This interrupt is disabled
//   </e>
//   <e.7> MR2R
//	 <i> 1 Reset on MR2: the TC will be reset if MR2 matches it.
//	 <i> 0 Feature disabled.
//   </e>
//   <e.8> MR2S
//	 <i> 1 Stop on MR2: the TC and PC will be stopped and TCR[2] will be set to 0 if MR2 matches the TC
//	 <i> 0 Feature disabled.
//   </e>
//   <e.9> MR3I
//	 <i> 1 Interrupt on MR3: an interrupt is generated when MR3 matches the value in the TC.
//	 <i> 0 This interrupt is disabled
//   </e>
//   <e.10> MR3R
//	 <i> 1 Reset on MR3: the TC will be reset if MR3 matches it.
//	 <i> 0 Feature disabled.
//   </e>
//   <e.11> MR3S
//	 <i> 1 Stop on MR3: the TC and PC will be stopped and TCR[3] will be set to 0 if MR3 matches the TC
//	 <i> 0 Feature disabled.
//   </e>
unsigned int mcr1_bin = 3;
// </h>
// <h> timer2 MCR
//   <e.0> MR0I
//	 <i> 1 Interrupt on MR0: an interrupt is generated when MR0 matches the value in the TC. 0
//	 <i> 0 This interrupt is disabled
//   </e>
//   <e.1> MR0R
//	 <i> 1 Reset on MR0: the TC will be reset if MR0 matches it.
//	 <i> 0 Feature disabled.
//   </e>
//   <e.2> MR0S
//	 <i> 1 Stop on MR0: the TC and PC will be stopped and TCR[0] will be set to 0 if MR0 matches the TC
//	 <i> 0 Feature disabled.
//   </e>
//   <e.3> MR1I
//	 <i> 1 Interrupt on MR1: an interrupt is generated when MR0 matches the value in the TC. 0
//	 <i> 0 This interrupt is disabled
//   </e>
//   <e.4> MR1R
//	 <i> 1 Reset on MR1: the TC will be reset if MR0 matches it.
//	 <i> 0 Feature disabled.
//   </e>
//   <e.5> MR1S
//	 <i> 1 Stop on MR1: the TC and PC will be stopped and TCR[1] will be set to 0 if MR1 matches the TC
//	 <i> 0 Feature disabled.
//   </e>
//   <e.6> MR2I
//	 <i> 1 Interrupt on MR2: an interrupt is generated when MR2 matches the value in the TC.
//	 <i> 0 This interrupt is disabled
//   </e>
//   <e.7> MR2R
//	 <i> 1 Reset on MR2: the TC will be reset if MR2 matches it.
//	 <i> 0 Feature disabled.
//   </e>
//   <e.8> MR2S
//	 <i> 1 Stop on MR2: the TC and PC will be stopped and TCR[2] will be set to 0 if MR2 matches the TC
//	 <i> 0 Feature disabled.
//   </e>
//   <e.9> MR3I
//	 <i> 1 Interrupt on MR3: an interrupt is generated when MR3 matches the value in the TC.
//	 <i> 0 This interrupt is disabled
//   </e>
//   <e.10> MR3R
//	 <i> 1 Reset on MR3: the TC will be reset if MR3 matches it.
//	 <i> 0 Feature disabled.
//   </e>
//   <e.11> MR3S
//	 <i> 1 Stop on MR3: the TC and PC will be stopped and TCR[3] will be set to 0 if MR3 matches the TC
//	 <i> 0 Feature disabled.
//   </e>
unsigned int mcr2_bin = 3;
// </h>
// <h> timer3 MCR
//   <e.0> MR0I
//	 <i> 1 Interrupt on MR0: an interrupt is generated when MR0 matches the value in the TC. 0
//	 <i> 0 This interrupt is disabled
//   </e>
//   <e.1> MR0R
//	 <i> 1 Reset on MR0: the TC will be reset if MR0 matches it.
//	 <i> 0 Feature disabled.
//   </e>
//   <e.2> MR0S
//	 <i> 1 Stop on MR0: the TC and PC will be stopped and TCR[0] will be set to 0 if MR0 matches the TC
//	 <i> 0 Feature disabled.
//   </e>
//   <e.3> MR1I
//	 <i> 1 Interrupt on MR1: an interrupt is generated when MR0 matches the value in the TC. 0
//	 <i> 0 This interrupt is disabled
//   </e>
//   <e.4> MR1R
//	 <i> 1 Reset on MR1: the TC will be reset if MR0 matches it.
//	 <i> 0 Feature disabled.
//   </e>
//   <e.5> MR1S
//	 <i> 1 Stop on MR1: the TC and PC will be stopped and TCR[1] will be set to 0 if MR1 matches the TC
//	 <i> 0 Feature disabled.
//   </e>
//   <e.6> MR2I
//	 <i> 1 Interrupt on MR2: an interrupt is generated when MR2 matches the value in the TC.
//	 <i> 0 This interrupt is disabled
//   </e>
//   <e.7> MR2R
//	 <i> 1 Reset on MR2: the TC will be reset if MR2 matches it.
//	 <i> 0 Feature disabled.
//   </e>
//   <e.8> MR2S
//	 <i> 1 Stop on MR2: the TC and PC will be stopped and TCR[2] will be set to 0 if MR2 matches the TC
//	 <i> 0 Feature disabled.
//   </e>
//   <e.9> MR3I
//	 <i> 1 Interrupt on MR3: an interrupt is generated when MR3 matches the value in the TC.
//	 <i> 0 This interrupt is disabled
//   </e>
//   <e.10> MR3R
//	 <i> 1 Reset on MR3: the TC will be reset if MR3 matches it.
//	 <i> 0 Feature disabled.
//   </e>
//   <e.11> MR3S
//	 <i> 1 Stop on MR3: the TC and PC will be stopped and TCR[3] will be set to 0 if MR3 matches the TC
//	 <i> 0 Feature disabled.
//   </e>
unsigned int mcr3_bin = 3;
// </h>
// <<< end of configuration section >>>

/******************************************************************************
** Function name:		enable_timer
**
** Descriptions:		Enable timer
**
** parameters:			timer number: 0 or 1
** Returned value:		None
**
******************************************************************************/
void enable_timer( uint8_t timer_num )
{
	switch (timer_num){
		case 0:
			LPC_TIM0->TCR = 1;
			break;
		case 1:
			LPC_TIM1->TCR = 1;
			break;
		case 2:
			LPC_TIM2->TCR = 1;
			break;
		case 3:
			LPC_TIM3->TCR = 1;
			break;
		default:
			break;
	}
	
  return;
}

/******************************************************************************
** Function name:		disable_timer
**
** Descriptions:		Disable timer
**
** parameters:			timer number: 0 or 1
** Returned value:		None
**
******************************************************************************/
void disable_timer( uint8_t timer_num )
{
  switch (timer_num){
		case 0:
			LPC_TIM0->TCR = 0;
			break;
		case 1:
			LPC_TIM1->TCR = 0;
			break;
		case 2:
			LPC_TIM2->TCR = 0;
			break;
		case 3:
			LPC_TIM3->TCR = 0;
			break;
		default:
			break;
	}
	
  return;
}

/******************************************************************************
** Function name:		reset_timer
**
** Descriptions:		Reset timer
**
** parameters:			timer number: 0 or 1
** Returned value:		None
**
******************************************************************************/
void reset_timer( uint8_t timer_num )
{
  uint32_t regVal;
	
	switch (timer_num){
		case 0:
			regVal = LPC_TIM0->TCR;
			regVal |= 0x02;
			LPC_TIM0->TCR = regVal;
			break;
		case 1:
			regVal = LPC_TIM1->TCR;
			regVal |= 0x02;
			LPC_TIM1->TCR = regVal;
			break;
		case 2:
			regVal = LPC_TIM2->TCR;
			regVal |= 0x02;
			LPC_TIM2->TCR = regVal;
			break;
		case 3:
			regVal = LPC_TIM3->TCR;
			regVal |= 0x02;
			LPC_TIM3->TCR = regVal;
			break;
		default:
			break;
	}
	
  return;
}

uint32_t compute_count(uint32_t TimeInterval, int exp)
{
    uint64_t base = 25000000ULL; // 0x17D7840
    uint64_t factor = 1;

    int i, e = (exp < 0) ? -exp : exp;

    for (i = 0; i < e; i++) {
        factor *= 10;
    }

    if (exp < 0) {
        base /= factor;
    } else {
        base *= factor;
    }

    uint64_t result = base * (uint64_t)TimeInterval;

    return (uint32_t)result;
}

uint32_t init_timer_sec ( uint8_t timer_num, uint32_t seconds, int exp)
{

	uint32_t count = compute_count(seconds, exp);

	switch (timer_num){
	
		case 0:
			// set match registers
			LPC_TIM0->MR0 = count;
			// set control 
			LPC_TIM0->MCR = mcr0_bin;
			// NVIC
			// enable and set NVIC interruption
			NVIC_EnableIRQ(TIMER0_IRQn);
			NVIC_SetPriority(TIMER0_IRQn, 1);
			return (1);
			
		case 1:
			// set match registers
			LPC_TIM1->MR0 = count;
			//set control
			LPC_TIM1->MCR = mcr1_bin;
			// enable and set NVIC interruption
			NVIC_EnableIRQ(TIMER1_IRQn);
			NVIC_SetPriority(TIMER1_IRQn, 1);
			return (1);
			
		case 2:
			// set match registers
			LPC_TIM2->MR0 = count;
			//set control
			LPC_TIM2->MCR = mcr2_bin;
			// enable and set NVIC interruption
			NVIC_EnableIRQ(TIMER2_IRQn);
			NVIC_SetPriority(TIMER2_IRQn, 1);
			return (1);
			
		case 3:
			// set match registers
			LPC_TIM3->MR0 = count;
			//set control
			LPC_TIM3->MCR = mcr3_bin;
			// enable and set NVIC interruption
			NVIC_EnableIRQ(TIMER3_IRQn);
			NVIC_SetPriority(TIMER3_IRQn, 1);
			return (1);
			
		default:
			break;
	}
	
  return (0);
}

uint32_t init_timer_count ( uint8_t timer_num, uint32_t count)
{

	switch (timer_num){
	
		case 0:
			// set match registers
			LPC_TIM0->MR0 = count;
			// set control 
			LPC_TIM0->MCR = mcr0_bin;
			// NVIC
			// enable and set NVIC interruption
			NVIC_EnableIRQ(TIMER0_IRQn);
			NVIC_SetPriority(TIMER0_IRQn, 1);
			return (1);
			
		case 1:
			// set match registers
			LPC_TIM1->MR0 = count;
			//set control
			LPC_TIM1->MCR = mcr1_bin;
			// enable and set NVIC interruption
			NVIC_EnableIRQ(TIMER1_IRQn);
			NVIC_SetPriority(TIMER1_IRQn, 1);
			return (1);
			
		case 2:
			// set match registers
			LPC_TIM2->MR0 = count;
			//set control
			LPC_TIM2->MCR = mcr2_bin;
			// enable and set NVIC interruption
			NVIC_EnableIRQ(TIMER2_IRQn);
			NVIC_SetPriority(TIMER2_IRQn, 1);
			return (1);
			
		case 3:
			// set match registers
			LPC_TIM3->MR0 = count;
			//set control
			LPC_TIM3->MCR = mcr3_bin;
			// enable and set NVIC interruption
			NVIC_EnableIRQ(TIMER3_IRQn);
			NVIC_SetPriority(TIMER3_IRQn, 1);
			return (1);
			
		default:
			break;
	}
	
  return (0);
}


void change_count(uint8_t timer_num, uint32_t count){

	switch (timer_num){
	
		case 0:
			LPC_TIM0->MR0 = count;
			break;
			
		case 1:
			LPC_TIM1->MR0 = count;
			break;
			
		case 2:
			LPC_TIM2->MR0 = count;
			break;
			
		case 3:
			LPC_TIM3->MR0 = count;
			break;
			
		default:
			break;
	}
	
}


void change_sec(uint8_t time_num, uint32_t seconds, int exp){
	uint32_t count = compute_count(seconds, exp);
	change_count(time_num, count);
}

uint32_t is_counting( uint8_t timer_num ){
	switch (timer_num){
		case 0:
			return LPC_TIM0->TCR;
		case 1:
			return LPC_TIM1->TCR;
		case 2:
			return LPC_TIM2->TCR;
		case 3:
			return LPC_TIM3->TCR;
		default:
			return 0;
	}
}

/******************************************************************************
**                            End Of File
******************************************************************************/
