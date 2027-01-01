
/* Includes ------------------------------------------------------------------*/
#include "main.h"
#include <stdio.h>

#include "RTOSKernal.h"
#include <RTOS_Semaphore.h>

#if 1
#include "systick.h"
#include "bsp.h"
#include "uart.h"
#endif

void periodicTask1(void);
void periodicTask2(void);
void periodicTask3(void);
uint32_t pcount1,pcount2, pcount3;

semaphore_t semaphore1;

int main(void)
{
  /* USER CODE BEGIN 1 */

	//struct common_apis_structure *common_apis = (struct common_apis_structure *)0x800c000;
	usart2_init();   // debug uart

	//systick_init();

	usart2_init();

	button_init();

	led_init();
	semaphore_init(&semaphore1,1,1);


	Task_connection_RR();
		/* Set the Round Robin time slice(quanta) */


	/* Initialize Kernel order changes ---------------*/
	os_systick_init(10);
		/* Add threads */


	AddPeriodicThread(&periodicTask1,100);
	AddPeriodicThread(&periodicTask2,100);
	AddPeriodicThread(&periodicTask3,100);

	OSkernalInit();

	osSchedulerLaunch();


  while (1)
  {
	  printf("rtos main IS RUNING ....\n\r");

	 // delay(1);
  }
}

void periodicTask1(void){

	if(semaphore_wait(&semaphore1) == SEMAPHORE_AVAILABLE)
	{
		pcount1++;
		semaphore_give(&semaphore1);
	}else
	{
		//Os_taskYield();
	}

}

void periodicTask2(void){

	if(semaphore_wait(&semaphore1) == SEMAPHORE_AVAILABLE)
	{
		pcount2++;
		semaphore_give(&semaphore1);
	}else
	{
		//Os_taskYield();
	}
}

void periodicTask3(void){

	if(semaphore_wait(&semaphore1) == SEMAPHORE_AVAILABLE)
	{
		pcount3++;
		semaphore_give(&semaphore1);
	}else
	{
		//Os_taskYield();
	}
}
