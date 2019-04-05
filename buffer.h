#ifndef _BUFFER_H_
#define _BUFFER_H_

/*
 *实现为地址连续的一次性分配的缓冲区。
 */
 


typedef struct buf_t {
	unsigned int head;			/*指向第一个数据在缓冲区中的位置*/
	unsigned int tail;			/*指向第一个空闲在缓冲区中的位置*/
	char	r_buf[0];		/*缓冲区实际开始内存地址*/
} buf_t;

/*
 * deprecated! Use semaphore operation instead!
 *
#define BUF_EMPTY(buf) \
	( (buf)->head == (buf)->tail )

#define BUF_FULL(buf) \
	 ( GET_BUF_INUSE((buf)) == ROUND_BUF_SIZ )

#define GET_BUF_INUSE(buf) \
		(buf)->tail - (buf)->head >= 0 ? \
		(buf)->tail -(buf)->head: \
		(buf)->tail - (buf)->head + ROUND_BUF_SIZ

#define FAKE_BUF_EMPTY(buf, p_head) \
	( (p_head) == (buf)->tail)

*/

/*读取缓冲区时，超越缓冲区边界*/
#define READ_OUTOF_END(buf) \
	( (buf)->head == ROUND_BUF_SIZ )
	
/*写入缓冲区时，超越缓冲区边界*/
#define WRITE_OUTOF_END(buf) \
	( (buf)->tail == ROUND_BUF_SIZ )
	
/*预读取缓冲区时，指针ptr超越缓冲区边界*/	
#define PRE_READ_OUTOF_END(buf, p_head) \
	( (p_head) == ROUND_BUF_SIZ )

	
/*初始化一个大小为bufsiz的缓冲区，buf不为NULL时，将buf指向的变量指向分配的缓冲区*/
extern buf_t * init_buf(buf_t **buf);
/*从缓冲区中读取指定数量的字符*/
extern int read_buf(buf_t *buf, char *dest, unsigned int len );
/*向缓冲区中写入指定数量的字符*/
extern int write_buf(buf_t *buf, const char *src, unsigned int len);
/*从缓冲区中预读取指定数量的字符，缓冲区本身内部指针不改变*/
extern int pre_read_buf(buf_t *buf, char *dest, unsigned int len);
/*销毁指定的缓冲区*/
extern void destory_buf(buf_t **buf);
extern int GET_BUF_INUSE();

#endif
