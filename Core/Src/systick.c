/*
#include "systick.h"
#define BIT0				(1<<0)
#define BIT1				(1<<1)
#define BIT2				(1<<2)
#define BIT16				(1<<16)
#define ONE_SEC_LOAD    	16000000
#define BUS_FREQ    	    16000000

#define MILLISECOND_PRESCALAR  (BUS_FREQ/1000)

#define SYSTICK_ENABLE      BIT0
#define SYSTICK_TICKINT		BIT1
#define SYSTICK_CLKSOURCE	BIT2
#define SYSTICK_COUNTFLAG	BIT16


#define SOME_FREAKING_REGISTER (*(volatile uint32_t *)0x00000000)





Some implementations stop all the processor clock signals during deep sleep mode. If this
happens, the SysTick counter stops. Ensure software uses aligned word accesses to access the SysTick registers.
The SysTick counter reload and current value are not initialized by hardware.
This means the correct initialization sequence for the SysTick counter is:
1. Program reload value.
2. Clear current value.
3. Program Control and Status register.


#define INCREMENT_COUNT     1

static volatile uint32_t current_tick;
static volatile uint32_t current_tick_copied_instant;

uint32_t get_current_tick(void)
{
	__disable_irq();
	current_tick_copied_instant = current_tick;
	__enable_irq();

	return current_tick_copied_instant;
}

void delay(uint32_t delay)
{
	uint32_t start_time  = get_current_tick();
	uint32_t wait_time = delay;


	while((get_current_tick() - start_time) < wait_time){};

}

void SysTick_Handler(void)
{
	current_tick++;
}

void systick_init(uint32_t kernal_interrupt_time)
{
	// disable global interrupts
	__disable_irq();
	//Load the timer with number of clock cycles per second
	//SysTick->LOAD = ONE_SEC_LOAD - 1;      // every one second the timer reacher zero

	SysTick->LOAD = (kernal_interrupt_time * MILLISECOND_PRESCALAR) - 1;

	//clear systick current value register
	SysTick->VAL  = 0u;

	//select internal clock source
	SysTick->CTRL = SYSTICK_CLKSOURCE;
	//enable systick interrupt
	SysTick->CTRL |= SYSTICK_TICKINT;
	// enable systick
	SysTick->CTRL |= SYSTICK_ENABLE;
	//enable global interrupt
	__enable_irq();
}

*/

