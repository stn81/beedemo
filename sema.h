#ifndef _SEMA_H_
#define _SEMA_H_

#define SEMKEY  0x11223335

#define NUM_SEMAPHORE 3
#define BUF_MUTEX	0
#define B_EMPTY	1
#define B_FULL	2

extern int sem_id;
/*
 * B_EMPTY  
 *		SET BY: message processor
 *		CHECK BY: serial port monitor
 * B_FULL:
 *		SET BY: serial port monitor
 *		CHECK BY: message processor
 *
 * The "SETer" are responsible for the semaphore it sets.
 * The "CHECKer" are free to modify the semaphore it checks, 
 *										all as its will.
 *
 *	So, I get a conclusion:
 *		1. the message processor is free to modify B_FULL as its will.
 *			But it must be responsible for B_EMPTY.
 *		2. the serial port monitor is free to modify B_EMPTY as its will.
 *			But it must be responsible for B_FULL.
 *	After all ,when you modify the source codes relative with the two 
 *	thread communication.You should take great care of when to P() or V()
 *	these semaphores.
 *
 *	Follow this principle , it is more convinient 
 *	to admin the inter processes(or threads) communication.
 *							
 *	NOTE:
 *		All critical(responsible) semaphore update operation is encapsulated in 
 *		buffer_manage.c.  
 *							write by zkeey
 *							2009/03/14
 */
extern void init_sem();
extern void P(int sem_num, int op);
extern void V(int sem_num, int op);
extern void catch_sig(int signo);
extern int rm_sem();
extern void LOCK_BUF();
extern void UNLOCK_BUF();

#endif
