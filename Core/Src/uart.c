

/*

1. enable clock access to port A -> because the USART2 TX and RX pins are harwired to the following
USART2_TX -> PA2
USART2_RX -> PA3

2. Since the Port pins can have many alternate functionalities, you should pick your AF
3. USART2_TX -> AF07
USART2_RX -> AF07


3. Give clock access to USART2 hardware
4. configure the baudrate
5. ....
*/
#include "uart.h"

#define BIT13            (1<<13)
#define BIT3             (1<<3)
#define BIT7             (1<<7)


#define GPIOAEN             (1<<0)
#define MODER2_5_4th_BIT    (1<<5)
#define MODER2_7_6th_BIT    (1<<7)
#define DESIRED_BAUDRATE    115200
#define PHERPERAL_CLOCK     16000000
/*
 * On reset the 16 MHz internal RC oscillator is selected as the default CPU clock. The
16 MHz internal RC oscillator is factory-trimmed to offer 1% accuracy at 25 °C. The
application can then select as system clock either the RC oscillator or an external 4-26 MHz
clock source. This clock can be monitored for failure. If a failure is detected, the system
automatically switches back to the internal RC oscillator and a software interrupt is
generated (if enabled).
 */
#define USART_EN            BIT13
#define USART_TX_EN         BIT3
#define USART2_TXE			BIT7
/*
 TXE: Transmit data register empty
This bit is set by hardware when the content of the TDR register has been transferred into
the shift register. An interrupt is generated if the TXEIE bit =1 in the USART_CR1 register. It
is cleared by a write to the USART_DR register.
0: Data is not transferred to the shift registeR
*/




void set_baudrate(uint32_t perpheral_clock,uint32_t Baudrate);
void usart2_write(char ch);

// ? : why int in ch
int __io_putchar(int ch)
{
	usart2_write(ch);
	return ch;
}

/*
int __io_putchar(int ch)
{
	 HAL_UART_Transmit (&huart2, (uint8_t *)&ch, sizeof(ch), HAL_MAX_DELAY);
	 return ch;
}*/

void usart2_init(void)
{
	//GPIO A is connected with the AHB1 bus with-> RCC_AHB1ENR - 0th bit is controlling the GPIOAEN
	RCC->AHB1ENR |= GPIOAEN;
    // 5TH AND 4TH BIT need to 1 and 0 respectively for AF mode
	GPIOA->MODER &= ~(3<<4);   // FOR PA2   for now tx alone is configured
	GPIOA->MODER |= (1<<5);   // FOR PA2

	// GPIOA -> pa2,3 to AF07 mode
	//GPIO alternate function low register (GPIOx_AFRL) (x = A..E and H    -> 0111: AF7;
	//AFRL2 is resevered 11 10 9 8  bits

	GPIOA->AFR[0]  &= ~(0xf<<8);
	GPIOA->AFR[0]  |= 1<<8;
	GPIOA->AFR[0]  |= 1<<9;
	GPIOA->AFR[0]  |= 1<<10;


/* Bit 17 USART2EN: USART2 clock enable
Set and cleared by software.
0: USART2 clock disabled
1: USART2 clock enabled*/
	RCC->APB1ENR |= 1<<17;

	set_baudrate(PHERPERAL_CLOCK,DESIRED_BAUDRATE);

	USART2->CR1 = USART_EN;     // setting other bits zer0 except 13th

	USART2->CR1 |= USART_TX_EN;
}


void set_baudrate(uint32_t perpheral_clock,uint32_t Baudrate)
{
	USART2->BRR =  (perpheral_clock + (Baudrate/2)) / Baudrate;
}


void usart2_write(char ch)
{
	// hardware write 1 whenever the data is moved to shift register. writing to DR clears the TXE bit
	while((USART2->SR & USART2_TXE) == 0){}
	USART2->DR   = ch & 0xFF;
	//Note :  DR is a 8 bit register
}





