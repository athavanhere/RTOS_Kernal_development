/*
 * RTOS_Semaphore.h
 *
 *  Created on: Dec 27, 2026
 *      Author: ABALAKR2
 */

#ifndef INC_RTOS_SEMAPHORE_H_
#define INC_RTOS_SEMAPHORE_H_
#include <stdint.h>
typedef struct{
	uint8_t num_of_keys;
	uint8_t currently_available;
} semaphore_t;

typedef enum{
	SEMAPHORE_INIT_FAIL = 0,
	SEMAPHORE_INIT_PASS,
	SEMAPHORE_NOT_AVAILABLE,
	SEMAPHORE_AVAILABLE
}e_semaphore;

e_semaphore semaphore_init(semaphore_t *,int ,int);
e_semaphore semaphore_wait(semaphore_t *);
void semaphore_give(semaphore_t *);

#endif /* INC_RTOS_SEMAPHORE_H_ */
