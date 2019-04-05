#include <string.h>
#include <stdlib.h>
#include <unistd.h>
#include <errno.h>
#include <semaphore.h>
#include <sys/ioctl.h>
#include "def.h"
#include "beedemo.h"
#include "msglist.h"
#include "interf.h"
#include "serial.h"
#include "utils.h"
#include "bee_func.h"
#include "sema.h"

/*显示菜单，供与用户交互线程使用*/
void show_menu()
{
	int m_size;
	typedef struct m_cell {
#define MENU_LEN 		24
		char show[MENU_LEN];
		char cmd[3];
	}menu_t;

	menu_t menu[] = {
			{"List STATE\t","ls"},
			{"BEGIN SEND\t", "bs"},
			{"SMART SEND\t", "ss"},
			{"CHANGE BAUD\t", "cb"},
			{"READ PROPERTY", "rp"},
			{"GET ID LIST\t", "gi"},
			{"CLEAR SRC\t", "cl"},
			{"CLEAR MSG\t", "cm"},
			{"EXIT\t\t", "q"},
	};
	
	printf("\t\tBeeDemo for Linux 1.0 \n\n");
	printf("\t\t\tWritten by zkeey 2009-03-12\n");
	printf("Current Setting:\n");
	printf("\tSerail Port:%s\tBaud Rate:%d\n\n", 
			SERIAL_PORT, baud_rate);
	printf("Function Provided:\n");
	m_size = sizeof(menu) / sizeof(menu_t);
	int i;
	for( i = 0; i < m_size; i++ ) {
		printf("\t%2d.%s (%s)\n", i+1, menu[i].show, menu[i].cmd);
	}
	printf("\n");
}

void send_setting()
{
	char ch;
	char need_change = 'y';
	while(need_change == 'y') {
		printf("please input info needed:\n");
		printf("Dest ID:");
		fget_str(dest_ID, sizeof(dest_ID), stdin);
		
		printf("\nData:");
		bzero(data_tosend, sizeof(data_tosend));
		fflush(stdout);
		read(0, data_tosend, sizeof(data_tosend));
	
		printf("\nTime delay for each send:");
		scanf(" %u", &time_delay);
		printf("\nPackets Num:");
		scanf(" %u", &p_count);
		fgetc(stdin);
		
		printf("The Send setting is shown below:\n");
		printf("\nDest ID : %s\n", dest_ID);
		printf("Data:%s\n", data_tosend);
		printf("Time delay for each send:%u\n", time_delay);
		printf("Packets Num:%u\n", p_count);
		printf("\nDo you want to change?[y/n]__\b\b");
		need_change = (char )fgetc(stdin);
		ch = fgetc(stdin);
		if( ch != '\n')
			ungetc(ch, stdin);
	}
	printf("Ready to send!\n");
}

/*与用户交互线程*/
void *program_guide(void *arg)
{
	char user_cmd[16];
	char ch;
	char yesno;	
	printf("%c[2J", 0x1b);		/*清除屏幕*/
	printf("%c[0;0H", 0x1b);
	show_menu();
	while(1) {
		printf("\nBeeDemo>");
		bzero(user_cmd, sizeof(user_cmd));
		ch = fgetc(stdin);
		if( ch != '\n')
			ungetc(ch, stdin);
			
		fget_str(user_cmd, sizeof(user_cmd), stdin);
		
		if( strlen(user_cmd) == 0 )
			continue;
		else if( strncmp(user_cmd, "ls", strlen(user_cmd)) == 0 )
		{
			print_msglist(&mlist);
		}
		else if( strncmp(user_cmd, "bs", strlen(user_cmd)) == 0 ) 
		{
			//执行“开始发送”
			if(b_send) {
				printf("BUSY! Last task not commpleted!\n");
				printf("Stop it?[y/n]");
				yesno = fgetc(stdin);
				ch = fgetc(stdin);
				if( yesno == 'y' || yesno == 'Y' ) {
					stop_send();
					printf("Task stopped!\n");
				}
				else
					continue;
			}
			printf("===>begin send<===\n");
			send_setting();
			begin_send();
		}
		else if( strncmp(user_cmd, "ss", strlen(user_cmd)) == 0 )
		{
			//执行“智能发送”
			if(b_send) {
				printf("BUSY! Last task not commpleted!\n");
				printf("Stop it?[y/n]");
				yesno = fgetc(stdin);
				ch = fgetc(stdin);
				if( yesno == 'y' || yesno == 'Y' ) {
					stop_send();
					printf("Task stopped!\n");
				}
				else
					continue;
			}
			printf("===>smart send<===\n");
			send_setting();
			smart_send();
		}
		else if( strncmp(user_cmd, "cb", strlen(user_cmd)) == 0 )
		{
			//执行“修改baud”
			printf("===>change baud rate<===\n");
			change_baud();
			usleep(50);
		}
		else if( strncmp(user_cmd, "rp", strlen(user_cmd)) == 0 )
		{
			//执行“读属性”
			printf("===>Local Node Property<===\n");
			if(!property_set)
			{
				get_local_property();
				sleep(2);
			}
			if(property_set){	
				printf("HEX RECVed:\n");
				printf("%s\n", hexstream_recv);
				printf("Get Property success!\n");
				printf("ID:%s\t Property:%s\n", local_ID, property);	
			}
		}
		else if( strncmp(user_cmd, "gi", strlen(user_cmd)) == 0 )
		{
			//执行“获取id列表”
			get_addr_list();
			printf("===>Get ID list<===\n");
			sleep(10);
			printf("ID list : %s\n", ID_list);
		}
		else if( strncmp(user_cmd, "cl", strlen(user_cmd)) == 0 )
		{
			printf("%c[2J", 0x1b);		/*清除屏幕*/
			printf("%c[0;0H", 0x1b);
			show_menu();
		}
		else if( strncmp(user_cmd, "cm", strlen(user_cmd)) == 0 )
		{
			//clear message list
			destory_msglist(&mlist);
		}
		else if( strncmp(user_cmd, "q", strlen(user_cmd)) == 0 ) {
			exit(0);	
		}
		else {
			printf("!!ERR:Command can't understand!\n ");
		}
	}
}

	
