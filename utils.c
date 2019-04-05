#include <sys/types.h>
#include <string.h>
#include "utils.h"



void hex2str(const char *hexdata, char *strdata, int len)
{
	int i;
	for( i = 0; i < len; i++ )
	{
		switch( hexdata[i] & 0xf0 )
		{
		case 0x00:
			strdata[i*2] = '0';
			break;
		case 0x10:
			strdata[i*2] = '1';
			break;
		case 0x20:
			strdata[i*2] = '2';
			break;
		case 0x30:
			strdata[i*2] = '3';
			break;
		case 0x40:
			strdata[i*2] = '4';
			break;
		case 0x50:
			strdata[i*2] = '5';
			break;
		case 0x60:
			strdata[i*2] = '6';
			break;
		case 0x70:
			strdata[i*2] = '7';
			break;
		case 0x80:
			strdata[i*2] = '8';
			break;
		case 0x90:
			strdata[i*2] = '9';
			break;
		case 0xA0:
			strdata[i*2] = 'A';
			break;
		case 0xB0:
			strdata[i*2] = 'B';
			break;
		case 0xC0:
			strdata[i*2] = 'C';
			break;
		case 0xD0:
			strdata[i*2] = 'D';
			break;
		case 0xE0:
			strdata[i*2] = 'E';
			break;
		case 0xF0:
			strdata[i*2] = 'F';
			break;
		}

		switch (hexdata[i] & 0x0F)
		{
		case 0x00:
			strdata[i*2+1] = '0';
			break;
		case 0x01:
			strdata[i*2+1] = '1';
			break;
		case 0x02:
			strdata[i*2+1] = '2';
			break;
		case 0x03:
			strdata[i*2+1] = '3';
			break;
		case 0x04:
			strdata[i*2+1] = '4';
			break;
		case 0x05:
			strdata[i*2+1] = '5';
			break;
		case 0x06:
			strdata[i*2+1] = '6';
			break;
		case 0x07:
			strdata[i*2+1] = '7';
			break;
		case 0x08:
			strdata[i*2+1] = '8';
			break;
		case 0x09:
			strdata[i*2+1] = '9';
			break;
		case 0x0A:
			strdata[i*2+1] = 'A';
			break;
		case 0x0B:
			strdata[i*2+1] = 'B';
			break;
		case 0x0C:
			strdata[i*2+1] = 'C';
			break;
		case 0x0D:
			strdata[i*2+1] = 'D';
			break;
		case 0x0E:
			strdata[i*2+1] = 'E';
			break;
		case 0x0F:
			strdata[i*2+1] = 'F';
			break;
		}
	}
	strdata[i*2] = '\0';
}

void str2hex(const char *strdata, char *hexdata, int len)
{
	int i;
	for ( i = 0; i < len; i++ )
	{
		if (strdata[i*2] >= '0' && strdata[i*2] <= '9')
			hexdata[i] = (strdata[i*2] - 0x30) << 4;
		else
		{
			switch (strdata[i*2])
			{
			case 'A':
			case 'a':
				hexdata[i] = (char)0xA0;
				break;
			case 'B':
			case 'b':
				hexdata[i] = (char)0xB0;
				break;
			case 'C':
			case 'c':
				hexdata[i] = (char)0xC0;
				break;
			case 'D':
			case 'd':
				hexdata[i] = (char)0xD0;
				break;
			case 'E':
			case 'e':
				hexdata[i] = (char)0xE0;
				break;
			case 'F':
			case 'f':
				hexdata[i] = (char)0xF0;
				break;
			}
		}

		if (strdata[i*2+1] >= '0' && strdata[i*2+1] <= '9')		
			hexdata[i] |= (strdata[i*2+1] - 0x30);
		else
		{
			switch (strdata[i*2+1])
			{
			case 'A':
			case 'a':
				hexdata[i] |= (char)0x0A;
				break;
			case 'B':
			case 'b':
				hexdata[i] |= (char)0x0B;
				break;
			case 'C':
			case 'c':
				hexdata[i] |= (char)0x0C;
				break;
			case 'D':
			case 'd':
				hexdata[i] |= (char)0x0D;
				break;
			case 'E':
			case 'e':
				hexdata[i] |= (char)0x0E;
				break;
			case 'F':
			case 'f':
				hexdata[i] |= (char)0x0F;
				break;
			}
		}
	}
}


//===================================================
//Function: Cyclic Redundancy Check -16
//Description: 16位效验码计算
// CRC-CCITT: X^16+X^12+X^5+1  (0X1021)
// CRC-16;    X^16+X^15+X^2+1  (0X8005)
//===================================================


unsigned  CRC16(unsigned char *str, unsigned char len)
{
	unsigned char  i;
	unsigned crc = 0x0000;

	while( len-- != 0)
	{
		for( i = 0x80; i != 0; i/=2 )        // i/=2表示右移, i*=2表示左移
		{
			if( (crc & 0x8000) != 0 )
			{
				crc *= 2;                       // 余式CRC乘以2再求CRC
				crc ^= CRC16_POLY;
			}
			else
				crc *= 2;
			if ((*str & i) != 0)   crc ^= CRC16_POLY;     // 再加上本位的CRC
		}
		str++;
	}
	return crc;
}


/*去掉首位的空字符*/
char *fget_str(char  *s, int n, FILE * stream)
{
	char str_buf[n];
	char *s_ptr,*e_ptr;

	bzero(str_buf,sizeof(str_buf));
	fgets(str_buf,n,stream);
	
	s_ptr = str_buf;
	while(*s_ptr == '\040'){
		s_ptr++;
	}
	
	e_ptr = s_ptr;
	while((*e_ptr != '\0')&&(*e_ptr != '\n'))
		e_ptr++;
	if(e_ptr <= &str_buf[n-1])
		*e_ptr = '\0';
	else
		str_buf[n-1] = '\0';

	if(strlen(s_ptr) == 0)
		return NULL;
	else {
		bzero(s,n);
		strncpy(s,s_ptr,strlen(s_ptr));
	}
	
	return s_ptr;
}


