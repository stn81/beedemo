#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/ipc.h>
#include <sys/sem.h>
#include <errno.h>
#include "sema.h"
#include "def.h"
#include "beedemo.h"

int sem_id;
/*
union semun {
	int val;
	unsigned short *array;
	struct semid_ds *buf;
	struct seminfo *__buf;
};
*/


void init_sem()
{
	struct sembuf ops[NUM_SEMAPHORE];
	sem_id = semget(SEMKEY, 0, 0);
	if(sem_id == -1) {
		errno = 0;
		sem_id = semget(SEMKEY, NUM_SEMAPHORE, IPC_CREAT|IPC_EXCL|0666);
		if( sem_id == -1 ) {
			fprintf(stderr, "!!ERR:%s Create semaphore failed!\n", strerror(errno));
			return ;
		} else {
			ops[0].sem_num = BUF_MUTEX;
			ops[0].sem_op = 1;
			ops[0].sem_flg =0;
			ops[1].sem_num = B_EMPTY;
			ops[1].sem_op = ROUND_BUF_SIZ;
			ops[1].sem_flg = 0;
			ops[2].sem_num = B_FULL;
			ops[2].sem_op = 0;
			ops[2].sem_flg = 0;
			errno = 0;
			if( semop(sem_id, ops, NUM_SEMAPHORE) == -1 ) {
				fprintf(stderr, "!!ERR:%s Init semaphore array failed!\n",
						strerror(errno));
				return;
			}
		}
	} else {
		fprintf(stderr, "!!ERR:Clean up is not run last time. "
				"\nPlease run again!\n");
		return;
	}
}

void P(int sem_num, int op)
{
	struct sembuf ops[1];
	ops[0].sem_num = sem_num;
	ops[0].sem_op = -op;
	ops[0].sem_flg = 0;
	while( semop(sem_id, ops, 1) == -1 ) {
		if( errno == EINTR ) {
			errno = 0;
			continue;
		}
		else 
		{
			if(errno != EIDRM && errno != EINVAL) 
				fprintf(stderr, "!!ERR:%s P Operation!\n", strerror(errno));
			return;	
		}
	}
}

void V(int sem_num, int op)
{
	struct sembuf ops[1];
	ops[0].sem_num = sem_num;
	ops[0].sem_op = op;
	ops[0].sem_flg = 0;
	while( semop(sem_id, ops, 1) == -1 ) {
		if( errno == EINTR ) {
			errno = 0;
			continue;
		}
		else 
		{
			if(errno != EIDRM && errno != EINVAL) 
				fprintf(stderr, "!!ERR:%s V Operation!\n", strerror(errno));
			return;
		}
	}
}

/*
void V(int sem_num, int op)
{
	struct sembuf ops[1];
	ops[0].sem_num = sem_num;
	ops[0].sem_op = op;
	ops[0].sem_flg = 0;
	int ret = -1;
	while(ret == -1) {
		errno = 0;
		ret = semop(sem_id, ops, 1);
		if(	ret == -1){
			if( errno == EINTR )
					continue;
			else if( errno != EIDRM ) {
				fprintf(stderr, "!!ERR:%s V Operation!\n", strerror(errno));
				exit(-1);
			}
		}
	}
}
*/


int rm_sem()
{
	errno = 0;
	if( semctl(sem_id, 0, IPC_RMID) == -1 ) {
		fprintf(stderr, "!!ERR:%s Remove semaphore failed!\n",
				strerror(errno));
		return -1;
	}
	return 0;
}



void LOCK_BUF()
{
	P(BUF_MUTEX, 1);
}

void UNLOCK_BUF()
{
	V(BUF_MUTEX, 1);
}
