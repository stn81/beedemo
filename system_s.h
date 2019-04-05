#ifndef _SYSTEM_S_H_
#define _SYSTEM_S_H_

#define SEM_KEY  0x11223355

/*取系统时间, 格式为5位 "MM:SS"*/
extern void get_time(char *strtime);

/*计算两个上述时间表示方式的秒数差*/
extern unsigned int diff_sec(char *str_Stime, char *str_Etime);

/*设置内部定时器*/
extern void set_timer(int timer);

/*取消内部定时器*/
extern void kill_timer();

/*初始化随机数种子*/
extern void init_random(void);

/*获取0~max之间的随机数*/
extern long int get_random(long int max);
#endif
