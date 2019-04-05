#ifndef _BEE_FUNC_H_
#define _BEE_FUNC_H_

extern void get_local_property();
extern int addto_IDlist(char *ID_list, char *id);
extern void get_addr_list();
extern void stop_send();
extern void begin_send();
extern void smart_send();
extern void timer_handler(int signo);
extern void *msg_proc();
extern void change_baud();
#endif
