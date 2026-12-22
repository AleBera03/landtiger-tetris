/*
 * Fake registers, ONLY for the audio preview on the PC. music.c and lib_timer.c
 * are compiled as they are and write here instead of on the real peripherals.
 */

// same guard as the real header, so the real one is skipped if it comes later
#ifndef __LPC17xx_H__
#define __LPC17xx_H__

#include <stdint.h>

typedef struct { volatile uint32_t IR, TCR, TC, MCR, MR0; } FAKE_TIM;
typedef struct { volatile uint32_t DACR; } FAKE_DAC;
extern FAKE_TIM fake_tim[4];
extern FAKE_DAC fake_dac;

#define LPC_TIM0 (&fake_tim[0])
#define LPC_TIM1 (&fake_tim[1])
#define LPC_TIM2 (&fake_tim[2])
#define LPC_TIM3 (&fake_tim[3])
#define LPC_DAC  (&fake_dac)

typedef enum { TIMER0_IRQn = 1, TIMER1_IRQn, TIMER2_IRQn, TIMER3_IRQn } IRQn_Type;
static inline void NVIC_EnableIRQ(IRQn_Type n) { (void)n; }
static inline void NVIC_SetPriority(IRQn_Type n, uint32_t p) { (void)n; (void)p; }
static inline uint32_t __get_PRIMASK(void) { return 0; }
static inline void __set_PRIMASK(uint32_t v) { (void)v; }
static inline void __disable_irq(void) {}

#endif
