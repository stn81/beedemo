#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <errno.h>
#include <signal.h>
#include <semaphore.h>
#include <unistd.h>
#include <pthread.h>
#include "def.h"
#include "interf.h"
#include "serial.h"
#include "beedemo.h"
#include "buffer.h"
#include "msglist.h"
#include "bee_func.h"
#include "sema.h"




int s_fd; /*打开的串口文件描述符*/
msg_list mlist;	/*接受到的消息列表*/
char ID_list[IDLIST_LEN]; /*识别到的节点ID列表*/
bool property_set = false;

buf_t *s_buf; /*供串口程序和上层消息处理程序交互用的环行缓冲区*/
unsigned int baud_rate;		/*全局标志，发送波特率*/
unsigned int new_baudrate;  /*The new baud rate setted*/
char data_tosend[MAX_DATALEN];		/*当前要发送的数据*/
char hexstream_tosend[256]; 	/*当前正在发送的测试“消息”的16进制形式*/
char hexstream_recv[256];	/*当前接收到的测试“消息”16进制形式*/


unsigned int time_delay; /*当前发送的时间间隔*/
char dest_ID[ID_LEN*2+1];		/*当前发送的目标ID*/
char local_ID[ID_LEN*2+1]; /*local node ID*/
char property[64]; /*当前查询节点的节点属性*/
char dest_addr[500];


bool b_send;		/*全局标志，指示是否处于发送状态*/
bool b_rec ;		/*全局标志，指示当前发送是否被成功接收*/
bool b_smart ;		/*全局标志，指示是否处于智能发送状态*/
int wait_num;			/*全局变量，用户信号处理器中标记等待对方确认次数，每次等待10ms*/

char str_Stime[6];		/*当前发送的开始时间*/
char str_Etime[6];		/*当前发送的结束时间*/
int p_count;		/*当前指定发送的包数*/
int p_send;		/*当前已经发送的包数*/
int p_right;		/*当前成功发送的包数*/


sem_t S_DATA_ARRIVE;

void global_init();// 初始化函数
void init_timehandler(void);
void init_catch_sig(void);
void catch_sig(int signo);
void cleanup();



buf_t *s_buf;
int main(int argc, char **argv)
{
	pthread_t guide_t,serial_reader_t,msg_proc_t;
	if( argc == 1 )
		baud_rate = 38400; //default baudrate
	else if( argc == 3 ){
		if ( strncmp(argv[1], "-b", strlen(argv[1])) == 0 )
		{
			baud_rate = (unsigned int )atoi(argv[2]);
		}
		else
		{
			printf("Usage: %s [-b baudrate]\n", argv[0]);
			exit(0);
		}
	}
	else
	{
		printf("Usage: %s [-b baudrate]\n",argv[0]);
		exit(0);
	}
	atexit(cleanup);
	global_init();
	init_timehandler();
	init_catch_sig();
	
	
	sem_init(&S_DATA_ARRIVE,0,0);
	pthread_create(&guide_t,NULL,&program_guide,NULL);
	pthread_create(&serial_reader_t,NULL,&serial_reader,NULL);
	pthread_create(&msg_proc_t,NULL,&msg_proc,NULL);
	
	pthread_join(guide_t,NULL);
	pthread_join(serial_reader_t,NULL);
	pthread_join(msg_proc_t,NULL);
	
	return 0;
}

void global_init()
{
	if( 0 != init_serial(SERIAL_PORT))
		exit(-1);
	
	
	if( NULL == init_buf(&s_buf)) 
		exit(-1);
		
	init_sem();
	init_random();
	INIT_IDLIST(ID_list);
	if( 0 != init_msglist(&mlist)) {
		fprintf(stderr,"msglist initialization failed!\n");
		exit(-1);
	}
}
	
void init_timehandler(void)
{
	struct sigaction act;
	act.sa_handler = timer_handler;		
	act.sa_flags = 0;
	sigemptyset(&act.sa_mask);
	sigaction(SIGALRM, &act, NULL);
}
void init_catch_sig(void)
{
	struct sigaction act;
	act.sa_handler = catch_sig;
	act.sa_flags = 0;
	sigfillset(&act.sa_mask);
	sigaction(SIGINT, &act, NULL);
	sigaction(SIGTERM, &act, NULL);
	sigaction(SIGQUIT, &act, NULL);
}

/*catch signal and cleanup*/
void catch_sig(int signo)
{
	//cleanup();
	exit(-1);/*Just call the function that atexit registered!*/
}
void cleanup()
{
	int err = 0;
	printf("\nclean up start:\n");

	printf("\tSerial port closing\t\t.............");
	close(s_fd);
	printf("\tOK!\n");


	printf("\tSemaphore removing\t\t.............");
	if( 0 == rm_sem() ) {
		printf("\tOK!\n");
	} else {
		err++;
		printf("\tFAILED!\n");
	}

	printf("\tBuffer releasing\t\t.............");
	destory_buf(&s_buf);
	printf("\tOK!\n");

	printf("\tMessage list releasing\t\t.............");
	if( 0 == destory_msglist(&mlist) ) {
		printf("\tOK!\n");
	} else {
		err++;
		printf("\tFAILED!\n");
	}

	if( err == 0 )
		printf("clean up finished!\n");
	else {
		printf("clean up failed!\n");
	}
}

