/*
 * RTOS_Semaphore.c
 *
 *  Created on: Dec 23, 2026
 *      Author: ABALAKR2
 */
#include <RTOS_Semaphore.h>
#include "RTOSkernal.h"
//spin lock semaphore


#define ENABLE              1
#define DISABLE             0
#define SEMAPHORE_SPINLOCK  ENABLE
//#define SEMAPHORE_TASKYEILD 1

e_semaphore semaphore_init(semaphore_t *semaphore,int num_of_keys,int num_of_key_available_at_init)
{
	if((semaphore == NULL) || \
	   (num_of_keys < 1) || \
	   (num_of_key_available_at_init > num_of_keys) || \
	   (num_of_key_available_at_init <0))
	{
		return SEMAPHORE_INIT_FAIL;
	}

	semaphore->num_of_keys = num_of_keys;
	semaphore->currently_available = num_of_key_available_at_init;

	return SEMAPHORE_INIT_PASS;
}

/* semaphore_wait function attempts to take the key
 * if available take and it will use
 * else yield the task
 * NOTE : YIELD type of implementation will be suitable to be used in the periodic functions
 * escape scenario : in case if it's an event function, and an semaphore is occupied we will miss that even processing
 *                   in these scenario's manual re-trigger has to be handled till it's processed
 * */
e_semaphore semaphore_wait(semaphore_t *semaphore)
{

	if(semaphore == NULL)
		{return SEMAPHORE_INIT_FAIL;}
	while(1)
	{
		uint32_t primask = __get_PRIMASK();

		__disable_irq();

		if(semaphore->currently_available > 0)
		{
			semaphore->currently_available--;

			//Os_taskYield();
			__set_PRIMASK(primask);
			return SEMAPHORE_AVAILABLE;
		}
		__set_PRIMASK(primask);
	}

}

void semaphore_give(semaphore_t *semaphore)
{
	if (semaphore == NULL)
	        return;

	uint32_t primask = __get_PRIMASK();

	__disable_irq();

	if(semaphore->currently_available < semaphore->num_of_keys)
	{
		semaphore->currently_available += 1;
	}

	__set_PRIMASK(primask);
}








