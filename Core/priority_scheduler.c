/*
 * priority_scheduler.c
 *
 *  Created on: Dec 24, 2026
 *      Author: ABALAKR2
 */

/*

Our scheduler follows three rules:

The highest-priority READY task always runs.
A higher-priority task preempts a lower-priority task when it becomes READY.
Tasks with equal priorities execute using Round Robin.

Important: If TASK1 continuously executes without blocking, TASK2 and TASK3 will never execute.

That's expected behavior for a strict priority scheduler.

Priority 0: Highest
Priority 255: Lowest

State			Meaning
READY			Task can execute
RUNNING	Task 	currently executing
BLOCKED			Waiting for an event, semaphore, or delay
SUSPENDED		Explicitly disabled


 *
 * */
/* first job :  get the least number in an arrary of certain categrories */

#include <stdint.h>
#include "RTOSkernal.h"
#include <stdio.h>

typedef enum
{
    TASK_READY,
    TASK_RUNNING,
    TASK_BLOCKED,
    TASK_SUSPENDED
} TaskState_t;

struct TCB_structure
{
    uint32_t *stack_pointer;
    struct TCB_structure *next_stack_pointer;

    uint8_t priority;
    TaskState_t state;
};


//void Task_connection_Priority(void)
//{
//    __disable_irq();
//
//    for(uint8_t i = 0; i < TASKS_COUNT; i++)
//    {
//        TCB_stack_init(i);
//
//        Task[i].state = TASK_READY;
//
//        Task[i].next_stack_pointer = NULL;
//    }
//
//    Task[0].priority = 3;
//    Task[1].priority = 1;
//    Task[2].priority = 2;
//
//    current_running_task_ptr = NULL;
//
//    __enable_irq();
//}

//struct TCB_structure *OS_SelectNextTask(void)
//{
//    struct TCB_structure *selected_task = NULL;
//
//    for(uint8_t i = 0; i < TASKS_COUNT; i++)
//    {
//        if(Task[i].state == TASK_READY ||
//           Task[i].state == TASK_RUNNING)
//        {
//            if(selected_task == NULL ||
//               Task[i].priority < selected_task->priority)
//            {
//                selected_task = &Task[i];
//            }
//        }
//    }
//
//    return selected_task;
//}

volatile uint32_t selected_task_id = 0xFFFFFFFF;

//void OS_TestPriorityScheduler(void)
//{
//    struct TCB_structure *next_task;
//
//    next_task = OS_SelectNextTask();
//
//    if(next_task != NULL)
//    {
//        selected_task_id = (uint32_t)(next_task - Task);
//    }
//}























