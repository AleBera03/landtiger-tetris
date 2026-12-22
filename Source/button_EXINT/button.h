#include "LPC17xx.h"

void BUTTON_init(void);

void EINT1_IRQHandler(void);
void EINT2_IRQHandler(void);
void EINT3_IRQHandler(void);

extern void (*int0_callback)(void);
extern void (*key1_callback)(void);
extern void (*key2_callback)(void);