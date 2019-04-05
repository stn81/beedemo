#ifndef _MEM_ALLOC_H_
#define _MEM_ALLOC_H_
#include <sys/types.h>
extern void *emalloc(size_t size);
extern void efree(void *ptr);
extern void *erealloc(void *ptr, size_t size);


#endif
