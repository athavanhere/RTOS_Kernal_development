#include <bsp.h>

#define BIT0             (1<<0)
#define BIT2             (1<<2)
#define BIT26            (1<<26)
#define BIT27            (1<<27)
#define BIT13  			 (1<<13)

#define GPIOAEN  BIT0
#define GPIOCEN  BIT2

#define IDR13    BIT13

//pa5 -> led , pc13 -> button
void led_init()
{
	//clock access to port A
	RCC->AHB1ENR |=  GPIOAEN;
	//Set mode as output
	GPIOA->MODER |= BIT0;
	GPIOA->MODER &= ~BIT2;
}

void led_on(void)
{
	GPIOA->ODR |=  BIT0;
}

void led_off(void)
{
	GPIOA->ODR &= ~BIT0;
}

void button_init(void)
{
	RCC->AHB1ENR |=  GPIOCEN;
	GPIOC->MODER &= ~BIT26;
	GPIOC->MODER &= ~BIT27;
}


uint8_t get_btn_state(void)
{
	if(GPIOC->IDR & IDR13)
	{
		//button pressed
		return 1;
	}
	return 0;
}
