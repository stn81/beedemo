#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <unistd.h>
#include "def.h"
#include "beedemo.h"
#include "bee_func.h"
#include "system_s.h"
#include "serial.h"
#include "buffer.h"
#include "mem_alloc.h"
#include "utils.h"
#include "sema.h"

/*获取对端节点属性*/
void get_local_property()
{
	PPT_USER ppt_user;
	unsigned int ret;
	
	memcpy(ppt_user.HEAD, HEAD_MARK, 3);
	memcpy(ppt_user.TAIL, TAIL_MARK, 3);
	ppt_user.COMMAND = CMD_RDID;

	ret = write_serial((char *)&ppt_user, sizeof(ppt_user));
	if( ret != sizeof(ppt_user) ) {
		fprintf(stderr, "!!ERR:get_local_property() doesn't write all demanded bytes !\n");
		return ;
	}
}


/*读地址表*/
void get_addr_list()
{
	PPT_USER ppt_user;
	unsigned int ret;
	
	memcpy(ppt_user.HEAD, HEAD_MARK, 3);
	memcpy(ppt_user.TAIL, TAIL_MARK, 3);
	ppt_user.COMMAND = CMD_EXTA;
	
hex2str((char *)&ppt_user, hexstream_tosend, sizeof(ppt_user));
printf("HEX SEND:\n");
printf("%s\n", hexstream_tosend);
	ret = write_serial((void *)&ppt_user, sizeof(ppt_user));
	if( ret != sizeof(ppt_user) ) {
		fprintf(stderr, "!!ERR:get_addr_list() doesn't write all demanded bytes !\n");
		return ;
	}
}
void stop_send()
{
	if( b_send )
	{
		kill_timer();
		b_send = false;
	}
}

/*开始发送*/
void begin_send()
{
	RVSD_USER  rvsd_user;
	unsigned  CRC_uint16;
	unsigned int ret;

	
	b_smart = false;
	
	/* 
	 * !!Attention:
	 *		The same data you send at different time,
	 *		may have difference in the windows XP version demo.
	 *		This is because the memory which was taken by 
	 *		rvsd_user is NOT SET TO ZERO .
	 *	
	 **/
	bzero(&rvsd_user, sizeof(rvsd_user));
	memcpy(rvsd_user.HEAD, HEAD_MARK, 3);
	memcpy(rvsd_user.TAIL, TAIL_MARK, 3);
	rvsd_user.COMMAND = CMD_SEND;
	str2hex(dest_ID, rvsd_user.ID, ID_LEN);
	rvsd_user.LEN = strlen(data_tosend);
	strcpy(rvsd_user.BUF, data_tosend);
	CRC_uint16 = CRC16((unsigned char *)&rvsd_user, sizeof(rvsd_user) - TAIL_LEN -2);
	rvsd_user.CHECK[0] = (CRC_uint16 >> 8) & 0xff;
	rvsd_user.CHECK[1] = CRC_uint16 & 0xff;

	ret = write_serial((char *)&rvsd_user, sizeof(rvsd_user));
	if( ret != sizeof(rvsd_user) ) {
		fprintf(stderr, "!!ERR:begin_send() doesn't write all demanded bytes!\n");
		return;
	}
	hex2str((char *)&rvsd_user, hexstream_tosend, sizeof(rvsd_user));
	printf("HEX DATA TO SEND:\n");
	write(1, hexstream_tosend, strlen(hexstream_tosend));
	//printf("\nTo see result, \"ls\" later please.\n");
	get_time(str_Stime);
	p_send = 1;
	p_right = 0;
	
	if(p_send < p_count)
	{
		b_send = true;
		set_timer(time_delay + get_random(5));
	}
}

	
/*智能发送*/
void smart_send()
{
	b_smart = true;

	
	RVSD_USER rvsd_user;
	unsigned CRC_uint16;
	unsigned int ret;
	
	/*开始发送*/
	memcpy(rvsd_user.HEAD, HEAD_MARK, 3);
	memcpy(rvsd_user.TAIL, TAIL_MARK, 3);
	rvsd_user.COMMAND = CMD_SEND;
	str2hex(dest_ID, rvsd_user.ID, ID_LEN);
	rvsd_user.LEN = strlen(data_tosend);
	strcpy(rvsd_user.BUF, data_tosend);
	CRC_uint16 = CRC16((unsigned char *)&rvsd_user, sizeof(rvsd_user) - TAIL_LEN -2);
	rvsd_user.CHECK[0] = (CRC_uint16 >> 8) & 0xff;
	rvsd_user.CHECK[1] = CRC_uint16 & 0xff;
	ret = write_serial((char *)&rvsd_user, sizeof(rvsd_user));
	if( ret != sizeof(rvsd_user) ) {
		fprintf(stderr, "!!ERR:smart_send() doesn't write all demanded bytes!\n");
		return;
	}
	
	hex2str((char *)&rvsd_user, hexstream_tosend, sizeof(rvsd_user));
	printf("HEX DATA TO SEND:\n");
	write(1, hexstream_tosend, strlen(hexstream_tosend));
	//printf("\nTo see result, \"ls\" later please.\n");
	get_time(str_Stime);
	
	p_send = 1;
	p_right = 0;
	
	if( p_send < p_count )
	{
		b_send = true;
		b_rec = false;
	
		set_timer(time_delay);
	}
}

/*超时信号处理器，因为消息发送要设定时间间隔*/
/* Run in main thread if SIGALARM is received.*/
void timer_handler(int signo)
{
	RVSD_USER rvsd_user;
	unsigned  CRC_uint16;
	unsigned int bytes_written;

	
	
	if( b_send )
	{
		bzero(&rvsd_user, sizeof(rvsd_user));	
		if( b_smart )
		{
			if( b_rec )
			{
				b_rec = false;
				wait_num = 0;
				memcpy(rvsd_user.HEAD, HEAD_MARK, 3);
				memcpy(rvsd_user.TAIL, TAIL_MARK, 3);
				rvsd_user.COMMAND = CMD_SEND;
				str2hex(dest_ID, rvsd_user.ID, ID_LEN);
				rvsd_user.LEN = strlen(data_tosend);
				strcpy(rvsd_user.BUF, data_tosend);
				CRC_uint16 = CRC16((unsigned char *)&rvsd_user, sizeof(rvsd_user) - TAIL_LEN -2);
				rvsd_user.CHECK[0] = (CRC_uint16 >> 8) & 0xff;
				rvsd_user.CHECK[1] = CRC_uint16 & 0xff;
	hex2str((char *)&rvsd_user, hexstream_tosend, sizeof(rvsd_user));
	printf("HEX DATA TO SEND:\n");
	write(1, hexstream_tosend, strlen(hexstream_tosend));
				bytes_written = write_serial((char *)&rvsd_user, sizeof(rvsd_user));
				
				get_time(str_Etime);
				
				p_send ++ ;
				kill_timer();
				if( p_send >= p_count )
				{
					b_send = false;
				}
				else
					set_timer(time_delay+get_random(5));
			}
			else
			{
				//对方还为收到，再设置一个更短的时间。
				kill_timer();
				set_timer(10);
				
				//等待时间不超过5秒
				if( wait_num++ > 500)
					b_rec = true;//如果一直未等到对方ACK， 则不再等待，继续发送
			}
		}
		else
		{
			memcpy(rvsd_user.HEAD, HEAD_MARK, 3);
			memcpy(rvsd_user.TAIL, TAIL_MARK, 3);
			rvsd_user.COMMAND = CMD_SEND;
			str2hex(dest_ID, rvsd_user.ID, ID_LEN);
			rvsd_user.LEN = strlen(data_tosend);
			strcpy(rvsd_user.BUF, data_tosend);
			CRC_uint16 = CRC16((unsigned char *)&rvsd_user, sizeof(rvsd_user)-TAIL_LEN -2);
			rvsd_user.CHECK[0] = (CRC_uint16 >> 8) & 0xff;
			rvsd_user.CHECK[1] = CRC_uint16 & 0xff;
	hex2str((char *)&rvsd_user, hexstream_tosend, sizeof(rvsd_user));
	printf("HEX DATA TO SEND:\n");
	write(1, hexstream_tosend, strlen(hexstream_tosend));
			bytes_written = write_serial((char *)&rvsd_user, sizeof(rvsd_user));
			
			get_time(str_Etime);
			
			p_send ++;
			
			kill_timer();
			if( p_send >= p_count ) {
				b_send = false;
			} else {
				set_timer(time_delay+get_random(5));
			}
		}
	}
}


void *msg_proc(void *arg)
{
	RVSD_USER rvsd_user;
	PPTRET_USER	pptret_user;
	ERR_USER     err_user;
#define TEMPLEN 128
	char temp_buf[TEMPLEN+1];
	unsigned  CRC_uint16;
	bool b_found, b_needmorebytes;
	char str_srcID[ID_LEN], str_tim[6];

	bool flag_rdid = true;
	bool flag_exta = true;
	while(1)
	{
		/*Check if there is at least CMD_RDID_LEN bytes in buffer*/
		P(B_FULL, CMD_RDID_LEN);
		V(B_FULL, CMD_RDID_LEN);
		bzero(temp_buf, TEMPLEN+1);
		pre_read_buf(s_buf, temp_buf, HEAD_LEN+1);//从缓冲区预取出4个字节
		if( strncmp((char *)temp_buf, HEAD_MARK, HEAD_LEN))//判断是否是数据的头
		{
			read_buf(s_buf, (char*)temp_buf, 1);//如果不是数据的头， 则丢掉第一个字节
			continue;
		}
		
		b_needmorebytes = false;
		//找到头，现在比较命令是否正确
		switch( temp_buf[HEAD_LEN] )
		{
		case CMD_ARRV:
			if( GET_BUF_INUSE() < CMD_SEND_LEN )
			{
				b_needmorebytes = true;
				break;		//缓冲区中的字节数至少应为CMD_SEND_LEN(84), 否则不处理
			}
			
			pre_read_buf(s_buf, (char *)&rvsd_user, CMD_SEND_LEN); //从缓冲区中预取出数据包
			if( strncmp((char *)rvsd_user.TAIL, TAIL_MARK, TAIL_LEN) ) //判断数据尾是否正确
			{
				read_buf(s_buf,temp_buf, HEAD_LEN);//数据的尾不正确，丢掉第一个数据，重头再来
				break;
			}
			
			read_buf( s_buf, (char *)temp_buf, sizeof(rvsd_user));//数据格式正确，将数据从缓冲区取出
			hex2str((char *)&rvsd_user, hexstream_recv, sizeof(rvsd_user)); //得到接收消息的16进制形式
			printf("\nHEX RECVed:\n");
			printf("%s\n", hexstream_recv);
			CRC_uint16 = CRC16((unsigned char *)&rvsd_user, sizeof(rvsd_user) - TAIL_LEN -2);//校验当前接收到数据CRC值
			if( rvsd_user.CHECK[0] != (char)((CRC_uint16 >> 8) & 0xff) || 
				rvsd_user.CHECK[1] != (char)(CRC_uint16 & 0xff))
			{
				fprintf(stderr, "!!ERR:CRC!\n");
				break;//CRC校验有误
			}
			hex2str(rvsd_user.ID, str_srcID, ID_LEN);//将当前接收到的数据的数据源ID存入临时字符数组
			rvsd_user.BUF[rvsd_user.LEN] = '\0'; //对数据区结尾处理
			msg_t *iter;
			
			b_found = find_msg(&mlist, str_srcID, rvsd_user.BUF, &iter);	//初始化b_found标志，用于稍后判断此消息是否已在消息列表中

			get_time(str_tim);//获取当前时间，用于更新消息的接收时间
			if( !b_found )
			{
				//这是第一个包，要添加到消息列表中
				printf("Get new message!\n");
				msg_t *msg = (msg_t *)emalloc(sizeof(msg));
				bzero(msg, sizeof(msg_t));
				strncpy(msg->ID, str_srcID, sizeof(msg->ID));//写入来源ID
				msg->ID[ID_LEN*2] = '\0';
				msg->sum_packnum = 1;			//初始化接收包总数
				strcpy(msg->Stime, str_tim);		//初始化第一次接收时间
				strcpy(msg->Etime, str_tim);		//初始化最后一次接收时间
				msg->sum_byte += strlen(rvsd_user.BUF); //初始化接收总字节数
				msg->rate = 0;	//初始化速度
				msg->err_packnum = 0;
				strncpy(msg->content, rvsd_user.BUF, strlen(rvsd_user.BUF));
				msg->content[rvsd_user.LEN] = '\0';
				add_msg(&mlist, msg);
			}
			else
			{
				//这是后续包
				printf("Update message info !\n");
				iter->sum_packnum ++;
				strncpy(iter->Etime, str_tim, sizeof(iter->Etime));     //更新最后一次接收时间
				iter->sum_byte += strlen(rvsd_user.BUF);//更新接收字节总数
				unsigned int time_sec;
				time_sec = diff_sec(iter->Stime, iter->Etime);//计算开始与结束的时间差
				if(time_sec) {
					iter->rate = iter->sum_byte / time_sec;
				}
				else{
					iter->rate = iter->sum_byte;
				}
			}		
			printf("\nTo see detail ,\"ls\" later.\n");
			break;

		case CMD_SEND:
			pre_read_buf(s_buf, (char *)&err_user, sizeof(ERR_USER));//从缓冲区中预取数据包
			if( strncmp((char *)err_user.TAIL, TAIL_MARK, TAIL_LEN) ) //检查数据尾是否正确
			{
				read_buf(s_buf,(char *)temp_buf, HEAD_LEN);//数据尾不正确，丢掉第一个数据
				break;
			}
			read_buf(s_buf, (char *)&err_user, sizeof(err_user));//数据格式正确，取出数据
			
			hex2str((char *)&err_user, hexstream_recv, sizeof(err_user));//获得接收消息的16进制形式
			if( !err_user.ERROR1 )
			{
				p_right ++ ;
				b_rec = true;		//对方已经接收到
			}
			else
				/*m_iSpeed++什么意思？*/;
			break;

		case CMD_WRBAUD://写波特率
			pre_read_buf(s_buf, (char *)&err_user, sizeof(err_user));
			if( strncmp((char *)err_user.TAIL, TAIL_MARK, TAIL_LEN) )
			{
				read_buf(s_buf, (char *)temp_buf, HEAD_LEN);
				break;
			}
			
			read_buf(s_buf, (char *)&err_user, sizeof(err_user)); //数据格式正确，取出数据
			
			hex2str((char *)&err_user, hexstream_recv, sizeof(err_user));
			
			if( !err_user.ERROR1 ) {
				printf("\n==>The baud rate of the module change succeeded!\n");
				printf("\t %d ====> %d\n",baud_rate, new_baudrate);
				printf("==>It will take effect after power on next time.\n");
				printf("Please REMEMBER to provide \"-b baudrate\" parameter\n");
			} else {
				printf("==!The baud rate of the module change failed!\n");
			}
			break;
		
		case CMD_RDID:
			if( flag_rdid == true ) {
				printf("FOR CMD_RDID ---recved %d BYTES\n", GET_BUF_INUSE());
				flag_rdid = false;
			}
			if( GET_BUF_INUSE() < sizeof(PPTRET_USER) )
			{
				b_needmorebytes = true;
				break; 
			}
			
			pre_read_buf(s_buf, (char *)&pptret_user, sizeof(PPTRET_USER));
			if( strncmp((char *)pptret_user.TAIL, TAIL_MARK, TAIL_LEN) )
			{
				read_buf(s_buf, (char *)temp_buf, HEAD_LEN);  //数据的尾不正确，丢掉第一个数据
				break;
			}
			
			read_buf(s_buf, (char *)&pptret_user, sizeof(pptret_user));
			hex2str((char *)&pptret_user, hexstream_recv, sizeof(pptret_user));
			CRC_uint16 = CRC16((unsigned char *)&pptret_user, sizeof(pptret_user) - TAIL_LEN -2);
			if( pptret_user.CHECK[0] != (char)((CRC_uint16 >> 8) & 0xff) ||
				pptret_user.CHECK[1] != (char)(CRC_uint16 & 0xff) )
			{
					break; //CRC校验错误
			}
			hex2str(pptret_user.ID, local_ID, ID_LEN);
			/*第1字节为模块节点的属性*/
			if( pptret_user.MODULE[0] == 0x00 )	//协调器
				strcpy(property, "coordinator");
			else if( pptret_user.MODULE[0] == 0x01 ) //路由器
				strcpy(property, "router");
			else if( pptret_user.MODULE[0] == 0x02 )
				strcpy(property ,"terminal device");//终端设备
			
			//第2字节为软件的版本
			//pptret_user.MODULE[1] = VERSION_BYTE;
			
			//第3字节为自己是否在网
			
			//第4、5字节为自己（本地）的短地址
			
			//第6-8字节保留
			property_set = true;
			break;
		
		case CMD_EXTA:
			/*Get ID List*/
			if(flag_exta  == true) {
				printf("FOR CMD_EXTA ---recved %d BYTES\n", GET_BUF_INUSE());
				flag_exta = false;
			}
			if( GET_BUF_INUSE() < CMD_SEND_LEN )
			{
				b_needmorebytes = true;
				break;		//缓冲区中的数据至少应为CMD_SEND_LEN(84), 否则不处理
			}
			
			pre_read_buf(s_buf, (char *)&rvsd_user, CMD_SEND_LEN );
			if( strncmp((char *)rvsd_user.TAIL, TAIL_MARK, TAIL_LEN) )
			{
				read_buf(s_buf, (char *)temp_buf, HEAD_LEN);//数据尾不正确，丢掉第一个数据
				break;
			}
			read_buf(s_buf, (char *)temp_buf, sizeof(rvsd_user));
			hex2str((char *)&rvsd_user, hexstream_recv, sizeof(rvsd_user));
			printf("HEX RECVed:\n");
			printf("%s\n", hexstream_recv);
			
			CRC_uint16 = CRC16((unsigned char *)&rvsd_user, sizeof(rvsd_user) -TAIL_LEN -2);
			if( rvsd_user.CHECK[0] != (char)((CRC_uint16 >> 8) & 0xff) ||
				rvsd_user.CHECK[1] != (char)(CRC_uint16 & 0xff))
			{
				fprintf(stderr, "!!ERR:CRC error!\n");
				break;//CRC校验错误
			}
			
			hex2str(rvsd_user.BUF, ID_list, rvsd_user.LEN);
			break;
		
		default:
			read_buf(s_buf, (char *)temp_buf, HEAD_LEN);
			break;
		}
		if( b_needmorebytes ) {
			usleep(1000);
			continue;
		}
	}
	printf("Message Process Thread EXITED !\n");
	return NULL;
}
	
void change_baud()
{
	ERR_USER err_user;
	int ret;
	char ch;
	printf("Lower baud rate may cause data congestion.\n");
	printf("The new setting baud rate will take effect after power on next time.\n");
	printf("Do you still want to change the baud rate?[y/n]");
	scanf("%c", &ch);
	if( 'y' == tolower(ch) ) {
		printf("Supported Baud Rate:\n");
		printf("\t1.2400\n");
		printf("\t2.4800\n");
		printf("\t3.9600\n");
		printf("\t4.19200\n");
		printf("\t5.38400\n");
		printf("\t6.115200\n");
		int sp_ch = 0;
		while( sp_ch <= 0 || sp_ch > 6 ){
			printf("Please input your choice:__\b\b");
			scanf(" %u", &sp_ch);
		}
			
		
		memcpy(err_user.HEAD, HEAD_MARK, 3);
		memcpy(err_user.TAIL, TAIL_MARK, 3);
		err_user.COMMAND = CMD_WRBAUD;
		switch( sp_ch -1 )
		{
		case 0:
			err_user.ERROR1 = 1;
			new_baudrate = 2400;
			break;
		case 1:
			err_user.ERROR1 = 2;
			new_baudrate = 4800;
			break;
		case 2:
			err_user.ERROR1 = 3;
			new_baudrate = 9600;
			break;
		case 3:
			err_user.ERROR1 = 4;
			new_baudrate = 19200;
			break;
		case 4:
			err_user.ERROR1 = 6;
			new_baudrate = 38400;
			break;
		case 5:
			err_user.ERROR1 = 8;
			new_baudrate = 152000;
			break;
		default:
			/**/
			break;
		} 
		ret = write_serial((char *)&err_user, sizeof(err_user));
		/*change baud have not implemented!
		Because the program it self must store the info 
		before it connect to zigbee node next time*/
	}
}
		
		
