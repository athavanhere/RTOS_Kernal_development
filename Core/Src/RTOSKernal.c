/*
 * RTOSkernal.c
 *
 *  Created on: Apr 19, 2026
 *      Author: ABALAKR2
 */

#include "RTOSkernal.h"
#include <stdio.h>


static uint8_t NumOfTaskCreated;


typedef enum
{
    TASK_READY,
    TASK_RUNNING,
    TASK_BLOCKED,
    TASK_SUSPENDED
} TaskState_t;

struct TCB_structure{
	uint32_t *stack_pointer;
	struct TCB_structure  *next_stack_pointer;

	uint8_t priority;
	TaskState_t state;
};

typedef void(*taskfuncptr)(void);

struct PeriodicTask{
	taskfuncptr task;
	uint32_t    period;
	uint32_t    timeleft;
};

//creating tasks declaration

void TASK1(void);
void TASK2(void);
void TASK3(void);
void os_systick_init(uint32_t kernal_interrupt_time);
void osSchedulerLaunch(void);
uint8_t AddPeriodicThread(void (*taskfuncptr)(void), uint32_t period);


typedef uint32_t TaskProfiler;

volatile TaskProfiler Task0_Profiler = 0, Task1_Profiler = 0, Task2_Profiler = 0;
struct PeriodicTask PeriodicTask_inst[MAX_NUM_OF_PERIODIC_TASKS];

// Dummy tasks to check the functionality of our RTOS
void TASK1(void)
{
	for(;;)
	{
		Task0_Profiler++;
	}
}

void TASK2(void)
{
	for(;;)
	{
		Task1_Profiler++;
	}
}

void TASK3(void)
{
	for(;;)
	{
	}
}

//creating tasks and its stacks
struct TCB_structure Task[TASKS_COUNT];
uint32_t Tasks_stack[TASKS_COUNT][SINGLE_TASK_STACK_SIZE];

//A pointer which tracks the current running task
struct TCB_structure *current_running_task_ptr;

void (*TASK_LIST_ARRAY[TASKS_COUNT])(void) = {TASK1,TASK2,TASK3};

/*Lets define how each task's stack should like
1. The ARM - CM has a way to store the few CPU register's if context switch occurs
Automatic Hardware Stacking
When any interrupt (including PendSV) occurs, the ARM hardware automatically
saves a subset of registers called the caller-saved registers (R0-R3, R12, LR, PC, and xPSR)
onto the current stack. This happens in hardware before a single line of your code runs

Remaining registers we have to store manually :)
 We have store some init values in our stack based on our design
 Reserve space for FULL CPU state before task starts
*/

void TCB_stack_init(uint8_t Task_ID)
{
	Task[Task_ID].stack_pointer = &Tasks_stack[Task_ID][SINGLE_TASK_STACK_SIZE - 16];
	//When an interrupt (PendSV) happens, hardware automatically pushes first 8 reg below:
/*	So memory layout looks like:
	Higher address
	┌─────────────────────────┐
	│ xPSR                    │  <- STACKSIZE - 1
	│ PC      R15             │  <- STACKSIZE - 2
	│ LR      R14             │
	│ R12                     │
	│ R3                      │
	│ R2                      │
	│ R1                      │
	│ R0                      │
   ----------------------------
	│ R11                     │
	│ R10                     │
	│ R9                      │
	│ R8                      │
	│ R7                      │
	│ R6                      │
	│ R5                      │
	│ R4                      │  <- STACKSIZE - 16
	└─────────────────────────┘
	Lower address


	Question : if no tasks were running at the start of boot, and we trigger a TASK for first time how it needs to be executed?

	The Core IDEA : pre-build a fake interrupt stack frame so the CPU thinks the task was already running */

    /* the following order is made to match the automatic stacking rule of ARM cortex - M */
	/*The xPSR will be stored at the top of the STACK (i.e., first one to be stored) */
	Tasks_stack[Task_ID][SINGLE_TASK_STACK_SIZE - 1] = (1<<24);   // setting T bit to 1

	/* PC - the Entry point */
	Tasks_stack[Task_ID][SINGLE_TASK_STACK_SIZE - 2] = (uint32_t)TASK_LIST_ARRAY[Task_ID];

	/* LR - the Entry point */
	Tasks_stack[Task_ID][SINGLE_TASK_STACK_SIZE - 3] = 0xFFFFFFFD;
	/* 0xFFFFFFFD is a special EXC_RETURN value used by CortexM to tell:
       Return from exception and run in Thread mode using PSP (Process Stack Pointer)
	0xFFFFFFFD = 1111 1111 1111 1111 1111 1111 1111 1101
	bit[0] = Return to Thread mode
	bit[2] = Use PSP (Process Stack Pointer)
	rest   = Reserved / fixed pattern
    */

	/*intialized with this stack frame with a known pattern, so that we know whether it is being used or not */
	for(int i=4; i<=11; i++)
	{
		Tasks_stack[Task_ID][SINGLE_TASK_STACK_SIZE - i] = 0xC0D1F1ED;
	}
}


void Task_connection_RR(void)
{
	/* Let connect the task in such a way that it works Like Round Robin */

    __disable_irq();
	for(int current_task=0; current_task<TASKS_COUNT; current_task++)
	{
		Task[current_task].next_stack_pointer = &Task[(current_task + 1)% TASKS_COUNT];

		TCB_stack_init(current_task);

	}

	/* Assigning task 0 as the first task to run*/
	current_running_task_ptr = &Task[0];

	__enable_irq();

}

/* Task connection with  priority */
#ifdef PRIORITY_SCHEDULER
void Task_connection_Priority(void)
{
    __disable_irq();

    for(uint8_t i = 0; i < TASKS_COUNT; i++)
    {
        TCB_stack_init(i);

        Task[i].state = TASK_READY;

        Task[i].next_stack_pointer = NULL;
    }

    Task[0].priority = 3;
    Task[1].priority = 1;
    Task[2].priority = 2;

    current_running_task_ptr = NULL;

    __enable_irq();
}
#endif



uint8_t AddPeriodicThread(void (*taskfuncptr)(void), uint32_t period)
{
	if((NumOfTaskCreated == MAX_NUM_OF_PERIODIC_TASKS) || (period < 1))
	{
		return 0;
	}

	PeriodicTask_inst[NumOfTaskCreated].task     = taskfuncptr;
	PeriodicTask_inst[NumOfTaskCreated].period   = period;
	PeriodicTask_inst[NumOfTaskCreated].timeleft = period - 1;
	/*timeleft tracks the time that a current running tasks time being taken  */

	NumOfTaskCreated++;
	return 1;
}

void periodicTaskRunner(void)
{
	 int i = 0;

	 for(i = 0; i<NumOfTaskCreated; i++)
	 {
		 if(PeriodicTask_inst[i].timeleft == 0)
		 {
			 PeriodicTask_inst[i].task();
			 PeriodicTask_inst[i].timeleft = PeriodicTask_inst[i].period - 1;
		 }
		 else
		 {
			 PeriodicTask_inst[i].timeleft--;
		 }
	 }
}


/* The CortexM4 CPU has 16 core registers (R0–R15). These registers are used for computation and storing intermediate data.
The Program Counter (R15) holds the address of the next instruction to execute.
The Stack Pointer (R13) points to the current top of the stack.
The Link Register (R14) stores the return address to allow the CPU to return after a function call or branch. */


/* Cortex-M4 Core Registers and Their Purpose

   R0  - R3   : Argument / Result registers
                Used for function parameters and return values

   R4  - R11  : General-purpose registers
                Used by application (callee-saved registers)

   R12        : IP (Intra-Procedure Scratch Register)
                Temporary register used during function calls

   R13        : SP (Stack Pointer)
                Points to the current top of the stack

   R14        : LR (Link Register)
                Holds the return address for function calls

   R15        : PC (Program Counter)
                Points to the next instruction to execute
*/

void Os_taskYield(void)
{
	SysTick->VAL  = 0u;
	SCB->ICSR     = 1 << 26; //Generate a SysTick interrupt as soon as possible.
}



void os_systick_init(uint32_t kernal_interrupt_time)
{
	// disable global interrupts
	__disable_irq();
	//Load the timer with number of clock cycles per second
	SysTick->LOAD = TEN_MILLI_SEC_LOAD - 1;      // every one second the timer reacher zero

	//SysTick->LOAD = (kernal_interrupt_time * MILLISECOND_PRESCALAR) - 1;

	//clear systick current value register
	SysTick->VAL  = 0u;

	NVIC_SetPriority(SysTick_IRQn,15);


	//select internal clock source
	SysTick->CTRL = SYSTICK_CLKSOURCE;
	//enable systick interrupt
	SysTick->CTRL |= SYSTICK_TICKINT;
	// enable systick
	SysTick->CTRL |= SYSTICK_ENABLE;
	//enable global interrupt
	__enable_irq();
}

void (*PeriodicTaskExec)(void);

void OSkernalInit(void)
{
	OSPeriodicTask_init(periodicTaskRunner,1000,6);
}

/* generating Timer interrupt every 1 ms */
void OSPeriodicTask_init(void(*task)(void),uint32_t freq, uint8_t priority)
{
	__disable_irq();
	PeriodicTaskExec = task;  /**/

	RCC->APB1ENR |= 1;
	TIM2->PSC     = 16-1;
	TIM2->ARR     = (1000000/freq) -1;
	TIM2->CR1     = 1;

	TIM2->DIER    |= 1;
	NVIC_SetPriority(TIM2_IRQn,priority);
	NVIC_EnableIRQ(TIM2_IRQn);
	__enable_irq();
}

void TIM2_IRQHandler(void)
{
	TIM2->SR = 0;   //Clearing the interrupt flag
	(*PeriodicTaskExec)();
}




__attribute__((naked)) void SysTick_Handler(void) // every cycle defined int the timebase , this interrupt is executed
{
	/*SUSPEND CURRENT THREAD*/

	/*Disable global interrupts*/
	__asm("CPSID	I");

	/*Save r4,r5,r6,r7,r8,r9,r10,11*/
	__asm("PUSH  {R4-R11}");

	/*Load address of currentPt into r0*/
	__asm("LDR R0, =current_running_task_ptr");

	/*Load r1 from address equals r0, i.e. r1 =currentPt*/
	__asm("LDR R1,[R0]");

	/*Store Cortex-M SP at address equals r1, i.e Save SP into tcb */
	__asm("STR SP,[R1]");

    /*CHOOSE NEXT THREAD*/

    /*Load r1 from a location 4bytes above address r1, i.e r1 = currentPt->next*/
	__asm("LDR R1,[R1,#4]");

	/*Store r1 at address equals r0, i.e currentPt =  r1*/
	__asm("STR	R1,[R0]");

	/*Load Cortex-M SP from address equals r1, i.e SP =  currentPt->stackPt*/
	__asm("LDR SP,[R1]");

	/*Restore r4,r5,r6,r7,r8,r9,r10,11*/
	__asm("POP {R4-R11}");

	/*Enable global interrupts*/
	__asm("CPSIE	I");

	/*Return from exception and restore r0,r1,r2,r3,r12,lr,pc,psr */
	__asm("BX	LR");

}
///*
//void osSchedulerLaunch(void)
//{
//	/*Load address of currentPt into R0*/
//	__asm("LDR R0,=current_running_task_ptr");
//
//	/*Load r2 from address equals r0,i.e r2 =currentPt*/
//	__asm("LDR R2,[R0]");
//
//	/*Load Cortex-M SP from address equals R2,i.e. SP = currentPt->stackPt*/
//	__asm("LDR  SP,[R2]");
//
//	/*Restore r4,r5,r6,r7,r8,r9,r10,r11*/
//	__asm("POP {R4-R11}");
//
//	/*Restore r12*/
//	__asm("POP {R12}");
//
//	/*Restore r0,r1,r2,r3*/
//	__asm("POP {R0-R3}");
//
//	/*Skip LR */
//	__asm("ADD  SP,SP,#4");
//
//	/*Create a new start location by popping LR*/
//	__asm("POP {LR}");
//
//	/*Skip PSR by adding 4 to SP*/
//	__asm("ADD  SP,SP,#4");
//
//	/*Enable global interrupts*/
//	__asm("CPSIE	I");
//
//	/*Return from exception*/
//	__asm("BX	LR");
//}
__attribute__((naked)) void osSchedulerLaunch(void)
{
    __asm("LDR  R0, =current_running_task_ptr");
    __asm("LDR  R2, [R0]");          // R2 = &Task[0]
    __asm("LDR  SP, [R2]");          // SP = Task[0].stack_pointer (points to R4 slot)
    __asm("POP  {R4-R11}");          // restore manually-saved regs, SP now at R12 slot
    __asm("POP  {R12}");             // restore R12
    __asm("POP  {R0-R3}");           // restore R0-R3
    __asm("POP  {LR}");              // LR = 0xFFFFFFFD (EXC_RETURN)
    __asm("POP  {PC}");              // jump to task entry (was stored as PC)
    // xPSR is left on stack but we're branching directly —
    // Actually better to mimic a real exception return:
}



