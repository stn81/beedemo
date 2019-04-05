#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <string.h>
#include <errno.h>


void *emalloc(size_t size)
{
	void *ptr;
	if( (int)size < 0 )
	{
		fprintf(stderr, "!!ERR:Won't malloc() apointer of size %ul !\n", size);
		exit(1);
	}
	/*Just for personal safety, increase the size by one*/
	size++;
	ptr = malloc(size);
	if( !ptr ) {
		int i;
		for( i = 0; (i<5) && ptr == NULL; i++ )
		{
			usleep(5000);
			ptr = malloc(size);
		}
		if( ptr == NULL )
		{
			fprintf(stderr, "!!ERR: %s Could not malloc() a pointer of size %ul !\n",
					strerror(errno), size);
			exit(1);
		}
	}
	bzero(ptr, size);
	return ptr;
}

/*usage: char *p = malloc(size);
	  efree(&p);
*/
void efree(void *ptr)
{
	char **p = ptr;
	if( p && *p ) {
		free(*p);
		*p = NULL;
	}
}	


void * erealloc(void *ptr, size_t size)
{
	void *ret;
	
	if( (int)size < 0 )
	{
		fprintf(stderr, "!!ERR:Won't realloc() apointer of size %ul !\n",  size);
		exit(1);
	}
	
	ret = realloc(ptr, size);
	if( !ret )
	{
		fprintf(stderr, "!!ERR: %s Could not realloc() a pointer of size %ul !\n",
					strerror(errno), size);
		exit(1);
	}
	return ret;
}


















