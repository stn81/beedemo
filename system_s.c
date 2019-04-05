#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <errno.h>
#include <sys/time.h>
#include <sys/types.h>
#include <unistd.h>
#include "system_s.h"


/*取系统时间, 格式为5位 MMSS*/
void get_time(char *strtime)
{
	time_t t_time;
	struct tm tm_st;
	t_time = time((time_t *)NULL);
	if(t_time == (time_t)-1 ) {
		fprintf(stderr, "!ERR:[%d] %s time() failed!\n", errno, strerror(errno));
		return;
	}
	if( NULL == localtime_r(&t_time, &tm_st) ) {
		fprintf(stderr, "!!ERR:[%d] %s localtime_r() failed!\n", errno, strerror(errno));
		return;
	}
	sprintf(strtime, "%02d:%02d", tm_st.tm_min, tm_st.tm_sec);
}


unsigned int diff_sec(char *str_Stime, char *str_Etime)
{
//时间格式预定为： "MM:SS"
	char m[3];
	char s[3];
	int  smin, ssec, emin, esec;
	memcpy(m, &str_Stime[0], 2);
	memcpy(s, &str_Stime[3], 2);
	m[2] = s[2] = '\0';
	smin = (short int)atoi(m);
	ssec = (short int)atoi(s);
	
	memcpy(m, &str_Etime[0], 2);
	memcpy(s, &str_Etime[3], 2);
	emin = (short int)atoi(m);
	esec = (short int)atoi(s);
	ssec += smin*60;
	esec += emin*60;
	esec = esec - ssec;
	return (esec >= 0 ? esec :esec + 3600);
}


/*设置内部定时器*/
void set_timer(int timer)
{
	struct itimerval value;
	value.it_value.tv_sec = 0;
	value.it_value.tv_usec = timer * 1000;/*设置位time 微秒*/
	value.it_interval = value.it_value;
	setitimer(ITIMER_REAL, &value, NULL);
}

/*取消内部定时器*/
void kill_timer()
{
	struct itimerval value;
	value.it_value.tv_sec = 0;
	value.it_value.tv_usec = 0;
	value.it_interval = value.it_value;
	setitimer(ITIMER_REAL, &value, NULL);
}

/*初始化随机数*/
void init_random(void)
{
	unsigned int seed;
	seed = time((time_t*)NULL) ^ getpid();
	srandom( seed );
}

/*获取一个0-max之间的随机数*/
long int get_random(long int max)
{
	long int ret;
	ret = random() % max;
	return ret;
}
