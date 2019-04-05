#ifndef _DEF_H_
#define _DEF_H_


#include <sys/types.h>
#define SERIAL_PORT "/dev/ttyS0"
#define   HEAD_MARK   "\x40\x55\xAA"              // 头标志
#define   TAIL_MARK   "\x26\x55\xAA"              // 尾标志
#define   CMD_ARRV    'A'                         // 有数据到达
#define   CMD_SEND    'P'                         // 请求发送数据
#define   CMD_RDID    'R'                         // 读模块（节点）ID及属性
#define   CMD_EXTA    'E'                         // 读地址表
#define   CMD_WRBAUD  'B'                         // 写波特率

#define   ID_LEN          4                       // ID的长度
#define   SAVE_LEN        2                       // 保存的ID的长度   2008.03.03
#define   MAX_DATALEN     70                      // 协议最大数据长度（字节）



#define   HEAD_LEN        3                       // 数据头的长度
#define   TAIL_LEN        3                       // 数据尾的长度
#define   CMD_SEND_LEN    (sizeof(RVSD_USER))       // 请求发送数据的包长度
#define   CMD_RDID_LEN    (HEAD_LEN+TAIL_LEN+1)   // 读模块（节点）ID及属性的包长度


#define SERIAL_PORT "/dev/ttyS0"	
#define ROUND_BUF_SIZ 1024		/*环型缓冲区的大小*/

#define ID_MAX_NUM	10	/*ID列表最大值*/
#define IDLIST_LEN	((ID_LEN+1)*ID_MAX_NUM) /*ID列表字节数*/
#define INIT_IDLIST(idlist)   memset((idlist), 0, IDLIST_LEN)

typedef enum {
	false = 0,
	true
	} bool;
	
typedef struct           // 请求发送，84字节长
{
  char HEAD[HEAD_LEN];
  char COMMAND;
  char ID[ID_LEN];
  unsigned char LEN;
  char BUF[MAX_DATALEN];
  char CHECK[2];
  char TAIL[TAIL_LEN];
}RVSD_USER;

typedef struct              // 模块属性的返回，21字节长
{
  char HEAD[HEAD_LEN];
  char COMMAND;
  char ID[ID_LEN];
  char MODULE[8];
  char CHECK[2];
  char TAIL[TAIL_LEN];
}PPTRET_USER;

typedef struct              // 读模块属性请求，7字节长
{
  char HEAD[HEAD_LEN];
  char COMMAND;
  char TAIL[TAIL_LEN];
}PPT_USER;

typedef struct              // 传送自己ID的结构,8字节长
{
	char HEAD[HEAD_LEN];
	char COMMAND;
	char ERROR1;
	char TAIL[TAIL_LEN];
}ERR_USER;

#endif
