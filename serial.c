#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <sys/ioctl.h>
#include <fcntl.h>
#include <termios.h>
#include <errno.h>
#include <string.h>
#include "def.h"
#include "serial.h"
#include "beedemo.h"
#include "sema.h"


/*设置波特率*/
static int set_speed(int fd, unsigned int speed);
/*设置raw模式*/
static int set_rawmode(int fd);



int init_serial(char *port)
{
	s_fd = open(port, O_RDWR);
	if( s_fd == -1 )
	{
		fprintf(stderr, "!!ERR:[%d]%s: Failed to open serial port %s\n", errno, strerror(errno), port);
		return -1;
	}
	if( 0 != set_speed(s_fd,baud_rate ) ) {
		fprintf(stderr, "!!ERR:[%d]%s:Failed to set serial speed!\n", errno, strerror(errno));
		return -1;
	}
	if( 0 != set_rawmode(s_fd) ) {
		fprintf(stderr, "!!ERR:[%d]%s:Failed set raw mode!\n", errno, strerror(errno)); 
		return -1;
	}
	return 0;
}

static int set_speed(int fd, unsigned int speed)
{
	int  i;
	int status;
	int sum_speed;
	speed_t new_ispeed, new_ospeed;
	static speed_t speed_arr[] = {
		B115200,
		B38400,
		B19200,
		B9600,
		B4800,
		B2400,
		B1200,
		B300,
	};
	static unsigned int name_arr[] = {
		115200,
		38400,
		19200,
		9600,
		4800,
		2400,
		1200,
		300,
	};
	
	struct termios opt;
	tcgetattr(fd, &opt);
	sum_speed = sizeof(speed_arr)/sizeof(speed_t);
	for( i = 0; i < sum_speed; i++ ) {
		if( speed == name_arr[i] ) {
			tcflush(fd, TCIOFLUSH);
			cfsetispeed(&opt, speed_arr[i]);
			cfsetospeed(&opt, speed_arr[i]);
			status = tcsetattr(fd, TCSANOW, &opt);
			if( status != 0 ) {
				
				return -1;
			}
			tcflush(fd, TCIOFLUSH);
			break;
		}
	}
	bzero(&opt, sizeof(opt));
	tcgetattr(fd, &opt);
	new_ispeed = cfgetispeed(&opt);
	new_ospeed = cfgetospeed(&opt);
	if( (new_ispeed != speed_arr[i]) || (new_ospeed != speed_arr[i]) ) {
		return -1;
	}
	return 0;
}
		
		

static int set_rawmode(int fd)
{
	struct termios opt; 
	if( tcgetattr( fd,&opt)  !=  0) { 
		fprintf(stderr, "!!ERR:[%d]%s:Failed to get serail attribute! \n", errno, strerror(errno));     
		return -1;  
	}
	//reference : OpenCommPort(strCom, iBaud, NOPARITY, ONESTOPBIT); 
	//设置无奇偶校验，1停止位。设置rawmode
	opt.c_iflag &= ~INPCK;
	opt.c_iflag |= IGNPAR;
	
       opt.c_oflag &= ~OPOST;
       
       opt.c_lflag &= ~(ECHO | ECHOE | ICANON | ISIG);
       
       opt.c_cflag &= ~(CSIZE | PARENB | CSTOPB | CRTSCTS);
       opt.c_cflag |= (CLOCAL | CREAD | CS8);
       
  	tcflush(fd,TCIOFLUSH);
	opt.c_cc[VTIME] = 0;    
	opt.c_cc[VMIN] = 1; 
	if (tcsetattr(fd,TCSANOW,&opt) != 0)   
		return -1;  
	return 0;
}
	

	

int write_serial(char *stream, size_t length)
{
	int num_write;
	size_t nleft = length;
	char *ptr = stream;


	while( nleft > 0 ) {
		num_write = write(s_fd, ptr, length);
		if( num_write <= 0 ) {
			if( errno == EINTR )
				num_write = 0;
			else {
				fprintf(stderr, "!!ERR:%s write serial!\n",
						strerror(errno));
				exit(-1);
			}
		}
		nleft -= num_write;
		ptr += num_write;
	}
	return length;
}
	
		
/*串口监视数据到达线程*/
void *serial_reader(void *arg)
{
	int len;	/*串口中到达的数据字节数*/
	int num_get;	/*从串口中取出的字节数*/
	int num_put;	/*写入缓冲取中的字节数*/
	int fd_ready;/*有数据到达的描述符*/
	fd_set input;
#define TEMPLEN_S 128
	char temp[TEMPLEN_S+1];
	struct timeval timeout;
	
	
	FD_ZERO(&input);
	FD_SET(s_fd, &input);
	timeout.tv_sec = 1;
	timeout.tv_usec = 0;
	while(1) {
		//fd_ready = select(s_fd+1, &input, NULL, NULL, &timeout);
		fd_ready = select(s_fd+1, &input, NULL, NULL, NULL);
		if( fd_ready < 0 ) {
			/*Error occured.*/
			fprintf(stderr, "!!ERR:[%d] select() failed!\n", errno);
			break ;
		} else if( fd_ready == 0 ) {
			/*Time OUT. will not happen */
			continue;
		} else	{
			/*Data Arrived */
			ioctl(s_fd, FIONREAD, &len);
			if( len > 0 ) {
				do {
					bzero(temp, sizeof(temp));
					errno = 0;

					num_get = read(s_fd, temp, TEMPLEN_S);
					if( num_get < 0 ) {
						if( errno == EINTR )
							continue;
						else {
							fprintf(stderr, "!!ERR:%s read serial port!\n",
									strerror(errno));
							exit(-1);
						}
					} else if( num_get > 0 ) { 
						num_put = write_buf(s_buf, temp, num_get);
						len -= num_get;
					} else
						break;
				}while( len > 0);
			}
		}
	}
	return NULL;
}
