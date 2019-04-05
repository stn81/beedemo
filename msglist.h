#ifndef _MSG_LIST_H_
#define _MSG_LIST_H_
#include "def.h"
#include <sys/types.h>

typedef struct msg_info {
	char ID[ID_LEN*2+1];
	unsigned int  sum_packnum;
	char Stime[6];
	char Etime[6];
	size_t  sum_byte;
	unsigned int rate;
	unsigned int err_packnum;
	char content[MAX_DATALEN];
	struct msg_info *next;
} msg_t;

/*所有收到的消息列表*/
typedef struct msg_list {
	struct msg_info ml_head;
	struct msg_info *ml_tail;
} msg_list;

extern int init_msglist(msg_list *mlist);
extern int get_msg_count(msg_list *mlist);
extern void print_msglist(msg_list *mlist);
extern int add_msg(msg_list *mlist, msg_t *msg);
extern int destory_msglist(msg_list *mlist);
extern bool find_msg(msg_list *mlist, char *id, char *content, msg_t **target);
#endif
