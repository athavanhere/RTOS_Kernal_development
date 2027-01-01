/*
 * RTOSkernal.h
 *
 *  Created on: Apr 19, 2026
 *      Author: ABALAKR2
 */

#ifndef INC_RTOSKERNAL_H_
#define INC_RTOSKERNAL_H_

#include "stm32f4xx.h"

//kernal thread management
// defining only 2 threads

#define TASKS_COUNT             3

//giving each thread 50 words size
#define SINGLE_TASK_STACK_SIZE  50
#define MAX_NUM_OF_PERIODIC_TASKS    3


//SYSTICK REGISTERS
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

#define TEN_MILLI_SEC_LOAD  160000


/*OS config*/
#define PRIORITY_SCHEDULER 0

void os_systick_init(uint32_t kernal_interrupt_time);

void osSchedulerLaunch(void);

void Task_connection_RR(void);

uint8_t AddPeriodicThread(void (*taskfuncptr)(void), uint32_t period);
void OSPeriodicTask_init(void(*task)(void),uint32_t freq, uint8_t priority);
void TCB_stack_init(uint8_t Task_ID);
void OSkernalInit(void);
void Os_taskYield(void);

#endif /* INC_RTOSKERNAL_H_ */
