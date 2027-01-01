

#ifndef INC_SYSTICK_H_
#define INC_SYSTICK_H_

#include "stm32f4xx.h"

void delay(uint32_t delay);
void systick_init(uint32_t kernal_interrupt_time);
uint32_t get_current_tick(void);

#endif /* INC_SYSTICK_H_ */
