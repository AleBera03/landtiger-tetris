/*********************************************************************************************************
**--------------File Info---------------------------------------------------------------------------------
** File name:           timer.h
** Last modified Date:  2014-09-25
** Last Version:        V1.00
** Descriptions:        Prototypes of functions included in the lib_timer, funct_timer, IRQ_timer .c files
** Correlated files:    lib_timer.c, funct_timer.c, IRQ_timer.c
**--------------------------------------------------------------------------------------------------------
*********************************************************************************************************/
#ifndef __TIMER_H
#define __TIMER_H

#include "LPC17xx.h"

#define TIMER_FREQUENCY 25000000		// PCLK of the timers, CCLK/4 = 25 MHz

/* init_timer.c */
uint32_t init_timer_sec( uint8_t timer_num, uint32_t seconds, int exp /*exponent of decimal base, e.g. 10^-2*/);
void change_sec(uint8_t time_num, uint32_t seconds, int exp);
uint32_t init_timer_count( uint8_t timer_num, uint32_t count);
void change_count(uint8_t timer_num, uint32_t count);
void enable_timer( uint8_t timer_num );
void disable_timer( uint8_t timer_num );
void reset_timer( uint8_t timer_num );
uint32_t is_counting( uint8_t timer_num );
/* IRQ_timer.c */
void TIMER0_IRQHandler (void);
void TIMER1_IRQHandler (void);
void TIMER2_IRQHandler (void);
void TIMER3_IRQHandler (void);
/* Callbacks */
extern void (*tim0_callback)(void);
extern void (*tim1_callback)(void);
extern void (*tim2_callback)(void);
extern void (*tim3_callback)(void);
/* Variables */

#endif /* end __TIMER_H */
/*****************************************************************************
**                            End Of File
******************************************************************************/
