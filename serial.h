#ifndef _SERIAL_H_
#define _SERAIL_H_
#include <sys/types.h>

extern int init_serial(char *port);
extern int write_serial(char *stream, size_t length);
extern void *serial_reader(void *arg);
#endif
