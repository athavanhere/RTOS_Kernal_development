/*
 * mailbox.c
 *
 *  Created on: Dec 24, 2026
 *      Author: ABALAKR2
 */

/* SingleCore mailbox design
What is a mailbox in an RTOS?
A mailbox is an inter-task communication mechanism.
It allows one task to send data to another task.

Mail_box_send algorithm

1. check inputs of a function are valid
2. Disable the interupts
3. check Whether the mailbox is already full, if so reject the latest send and enable interrupts
4. If slot available, Copy the data and set a status flag and enable the interupts

Mailbox_receive algorithm
0. Validate the inputs
1. Disable the interrupts
2. Moniter whether data is available
     - if yes, get the data,enable interrupts and return
     - if not, enable interrupts and return mailbox_empty


#include <stdint.h>
#include <stdbool.h>
#include <stddef.h>
typedef struct {
	uint32_t data;
	bool is_data_available;
}mailbox_t;

typedef enum{
	MAILBOX_INIT_PASS = 0,
	MAILBOX_INIT_FAIL,
	MAILBOX_FULL,
	MAILBOX_EMPTY,
	MAILBOX_OK,
	MAILBOX_INVALID
}e_mailbox;


e_mailbox mailbox_init(mailbox_t *mailbox)
{

	if(mailbox == NULL)
		{return MAILBOX_INIT_FAIL;}

	mailbox->data = 0;
	mailbox->is_data_available = FALSE;

	return MAILBOX_INIT_PASS;
}


e_mailbox mailbox_send(mailbox_t *mailbox, uint32_t data)
{
	if(mailbox == NULL)
			{return MAILBOX_INVALID;}

	uint32_t primask = __get_PRIMASK();

	__disable_irq();

	if(mailbox->is_data_available != FALSE)
	{
		__set_PRIMASK(primask);
		return MAILBOX_FULL;
	}

	mailbox->data = data;
	mailbox->is_data_available = TRUE;

	__set_PRIMASK(primask);
	return MAILBOX_OK;
}

e_mailbox mailbox_receive(mailbox_t *mailbox,uint32_t *data)
{
	if((mailbox == NULL) || (data == NULL))
			{return MAILBOX_INVALID;}

	uint32_t primask = __get_PRIMASK();

	__disable_irq();

	if(mailbox->is_data_available == FALSE)
	{
		__set_PRIMASK(primask);
		return MAILBOX_EMPTY;
	}

	*data = mailbox->data;
	mailbox->is_data_available = FALSE;

	__set_PRIMASK(primask);
	return MAILBOX_OK;
}


*/




