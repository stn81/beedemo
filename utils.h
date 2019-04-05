#ifndef _UTILS_H_
#define _UTILS_H_

#include <stdio.h>
#include <sys/types.h>
#define   CRC16_POLY  0x1021       // CRC检验算法用到的常量

extern void hex2str(const char *hexdata, char *strdata, int len);
extern void str2hex(const char *strdata, char *hexdata, int len);
extern unsigned CRC16(unsigned char *str, unsigned char len);
extern char *fget_str(char  *s, int n, FILE * stream);

#endif
