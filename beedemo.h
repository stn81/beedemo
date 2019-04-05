#ifndef _BEEDEMO_H_
#define _BEEDEMO_H_

#include <semaphore.h>
#include "def.h"
#include "msglist.h"
#include "buffer.h"


extern int s_fd; /*打开的串口文件描述符*/
extern msg_list mlist;	/*接受到的消息列表*/
extern char ID_list[IDLIST_LEN]; /*识别到的节点ID列表*/
extern bool property_set;

extern buf_t *s_buf; /*供串口程序和上层消息处理程序交互用的环行缓冲区*/
extern unsigned int baud_rate;		/*全局标志，发送波特率*/
extern unsigned int new_baudrate; /*the new baud rate setting..*/
extern char data_tosend[MAX_DATALEN];		/*当前要发送的数据*/
extern char hexstream_tosend[256]; 	/*当前正在发送的测试消息的16进制形式*/
extern char hexstream_recv[256];	/*当前接收到的测试消息16进制形式*/


extern unsigned int time_delay; /*当前发送的时间间隔*/
extern char dest_ID[ID_LEN*2+1];		/*当前发送的目标ID*/
extern char local_ID[ID_LEN*2+1];
extern char property[64]; /*当前查询节点的节点属性*/
extern char dest_addr[500]; //
extern bool b_send;		/*全局标志，指示是否处于发送状态*/
extern bool b_rec;		/*全局标志，指示当前发送是否被成功接收*/
extern bool b_smart;		/*全局标志，指示是否处于智能发送状态*/
extern int wait_num;			/*全局变量，用户信号处理器中标记等待对方确认次数，每次等待10ms*/

extern char str_Stime[6];		/*当前发送的开始时间*/
extern char str_Etime[6];		/*当前发送的结束时间*/
extern int p_count;		/*当前指定发送的包数*/
extern int p_send;		/*当前已经发送的包数*/
extern int p_right;		/*当前成功发送的包数*/
extern sem_t S_DATA_ARRIVE;

#endif
