/*
 * fpu.c
 *
 *  Created on: Jan 8, 2026
 *      Author: ABALAKR2
 */

#include "fpu.h"

void fpu_enable(void)
{
	/* CPACR ->  set bits 20, 21, 22, and 23 to 1 (writing 0xF to that 4-bit field)*/
	SCB->CPACR |= 1<<20;
	SCB->CPACR |= 1<<21;
	SCB->CPACR |= 1<<22;
	SCB->CPACR |= 1<<23;

}


