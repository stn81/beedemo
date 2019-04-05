#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <errno.h>
#include <sys/types.h>
#include <sys/ipc.h>
#include <sys/sem.h>
#include "def.h"
#include "mem_alloc.h"
#include "buffer.h"
#include "sema.h"



buf_t *init_buf(buf_t **buf)
{
	buf_t *temp_buf;
	size_t	 p_size;
	
	p_size = sizeof(buf_t) + ROUND_BUF_SIZ;
	temp_buf = (buf_t *)emalloc( p_size );
	if( temp_buf ) {
		bzero(temp_buf, p_size);
		temp_buf->tail = temp_buf->head = 0;
	}
		
	if( buf ) 
		*buf = temp_buf;
	return temp_buf;
}
/*Blocked Read .Always Success if return!*/
int read_buf(buf_t *buf, char *dest, unsigned int len)
{
	unsigned int nread;
	
	if( buf == NULL || dest == NULL ) {
		fprintf(stderr, "!!ERR:read_buf() argument is illegal!\n");
		return -1;
	}
	/* Each Read Lock can only be taken
	 * when the buffer have enough bytes to read. 
	 */
	P(B_FULL, len);
	LOCK_BUF();
	
	nread = 0;
	while( nread < len )
	{
		dest[nread++] = buf->r_buf[buf->head++];
		if( READ_OUTOF_END(buf) )
			buf->head = 0;
	}
	V(B_EMPTY, nread);
	UNLOCK_BUF();
	return nread;
}
/*Blocked write.Always success if return.*/
int write_buf(buf_t *buf, const char *src, unsigned int len)
{
	unsigned int nwritten;
	
	if( buf == NULL || src == NULL ) {
		fprintf(stderr, "!!ERR:write_buf() argument is illegal!\n");
		return -1;
	}
	/*
	 * Each write LOCK can only be taken 
	 * when the buffer has enough space to be written.*/	
	P(B_EMPTY, len);
	LOCK_BUF();
	nwritten = 0;
	while( nwritten < len )
	{
		buf->r_buf[buf->tail++] = src[nwritten++];
		if( WRITE_OUTOF_END(buf) )
		 	buf->tail = 0;
	}
	V(B_FULL, nwritten);
	UNLOCK_BUF();
	return nwritten;
}

int pre_read_buf(buf_t *buf, char *dest, unsigned int len)
{
	unsigned int nread, p_head;
	
	
	if( buf == NULL || dest == NULL ) {
		fprintf(stderr, "!!ERR:pre_read_buf() argument is illegal!\n");
		return -1;
	}
	/* Each Read Lock can only be taken
	 * when the buffer have enough bytes to read. 
	 */
	P(B_FULL, len);/*Test whether there is enough data*/
	LOCK_BUF();

	nread = 0;
	p_head = buf->head;
	while( nread < len )
	{
		dest[nread++] = buf->r_buf[p_head++];
		if( PRE_READ_OUTOF_END(buf,p_head) )
			p_head = 0;
	}
	V(B_FULL, len);/*set B_FULL to original value*/
	UNLOCK_BUF();
	return nread;
}
	

void destory_buf(buf_t **buf)
{
	buf_t **ptr = buf;
	if( ptr && *ptr)
		free(*ptr);
	*ptr = NULL;
}
	

int GET_BUF_INUSE()
{
	int value = -1;
	while( value == -1 ) {
		value = semctl(sem_id, B_FULL, GETVAL, 0);
		/*get semaphore value failed*/
		if(value == -1) {
			if( errno == EINTR )
				/*Interrupt by system call*/
				continue;
			else
			{
				/*The semaphore id is removed or other error*/
				if( errno != EIDRM && errno != EINVAL )
					fprintf(stderr, "!!ERR:%s Get_BUF_INUSE failed!\n",
							strerror(errno));
				exit(-1);
			}
		}
		/*Get value success!*/
		break;
	}
	return value;
}


