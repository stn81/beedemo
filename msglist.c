#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <pthread.h>
#include "def.h"
#include "msglist.h"

pthread_mutex_t ML_MUTEX;

void print_msglist(msg_list *mlist)
{
	msg_t *iter;
	int count;
	
	if( mlist == NULL ) {
		fprintf(stderr, "!!ERR:print_msg_list() argument is illegal!\n");
		return ;
	}
	count = 0;
	pthread_mutex_lock(&ML_MUTEX);
	if( mlist->ml_tail == &mlist->ml_head )
		printf("Haven't received data yet. \"ls\" later!\n");
	else {

		printf("No.  SrcID    nRec  Stime Etime SumByte (B/S) ErrNum  Content\n");
		for(iter = mlist->ml_head.next; iter != NULL; iter = iter->next)
		{
			count++;
			printf("%03d %-10s %-4u %-5s %-5s   %-6lu %-4u   %-3u %s\n",
				count, iter->ID, iter->sum_packnum, iter->Stime, iter->Etime,
			iter->sum_byte, iter->rate, iter->err_packnum, iter->content);
		}
	}
	pthread_mutex_unlock(&ML_MUTEX);
	printf("\n");
}

int add_msg(msg_list *mlist, msg_t *msg)
{
	if( mlist == NULL || msg == NULL ) {
		fprintf(stderr, "!!ERR:add_msg() argument is illegal!\n");
		return -1;
	}
	pthread_mutex_lock(&ML_MUTEX);
	mlist->ml_tail->next = msg;
	msg->next = NULL;
	mlist->ml_tail = msg;
	pthread_mutex_unlock(&ML_MUTEX);
	printf("Add message OK!\n");
	return 0;
}
bool find_msg(msg_list *mlist, char *id, char *content, msg_t **target)
{ 
	bool b_found = false;
	msg_t *iter;		//查询消息列表的遍历指针
	int comp_id, comp_content;//用于比较消息来源ID，和消息内容
	if( mlist == NULL || id == NULL || content == NULL ) {
		fprintf(stderr, "!!ERR:find_msg() argument is illegal!\n");
		return false;
	}
	pthread_mutex_lock(&ML_MUTEX);
	for( iter = &(mlist->ml_head); iter != NULL; iter = iter->next )
	{
		comp_id = strcmp(iter->ID, id);
		comp_content = strcmp(iter->content, content);
		if( (comp_id == 0) && (comp_content == 0) )
		{
			if( target != NULL )
				*target = iter;	
			b_found = true; //消息已经在列表中
			break;
		}
	}
	pthread_mutex_unlock(&ML_MUTEX);
	return b_found;
}

	
int init_msglist(msg_list *mlist)
{
	if( mlist == NULL ) {
		fprintf(stderr, "!!ERR:init_msglist() argument is illegal!\n");
		return -1;
	}
	mlist->ml_tail = &(mlist->ml_head);
	mlist->ml_head.next = NULL;
	return 0;
}

int destory_msglist(msg_list *mlist)
{
	if( mlist == NULL ) {
		fprintf(stderr, "!!ERR:destory_msglist() argument is illegal!\n");
		return -1;
	}
	msg_t *iter;
	pthread_mutex_lock(&ML_MUTEX);

	while( mlist->ml_head.next != NULL)
	{
		iter = mlist->ml_head.next;
		mlist->ml_head.next = mlist->ml_head.next->next;
		free(iter);
	}
	mlist->ml_tail = &mlist->ml_head;
	pthread_mutex_unlock(&ML_MUTEX);
	return 0;
}	
