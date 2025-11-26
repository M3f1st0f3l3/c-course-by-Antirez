#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

struct pls{
	long int len; //We use the keyword long to avoid padding
	//char *str; //Why we didn't use this notation previously?
	char str[20];	   //What happens if we fix the length?
};

#define HEXDUMP_CHARS_PER_LINE 8
void hexdump(void *p, size_t len){
	unsigned char *byte = p;
	size_t printed_offset = 0 ;
	for( size_t j=0; j < len; j++ ){
		printf("%02X ", byte[j]);

		if((j+1)%HEXDUMP_CHARS_PER_LINE==0 || (j == len - 1)){
			if(j==len-1){
				int pad = HEXDUMP_CHARS_PER_LINE - (len%HEXDUMP_CHARS_PER_LINE);
				pad %= HEXDUMP_CHARS_PER_LINE;
				for( int i = 0; i < pad; i++) printf("    ");
			}
			printf("\t");
			for( size_t i = printed_offset; i<=j; i++ ){
				char c = isprint(byte[i]) ? byte[i]: '.';
				printf("%c", c);

			}
			printf("\n"); //We will print in modulo 8 byte
			printed_offset = j ;
		}
	}

}

int main(void){
	struct pls s;

	s.len=10;
	//s.str=malloc(10+1); //Now I can't allocate memory, because the length is fixed
	memcpy(s.str, "1234567890", 11) ; //Memcpy will copy the string pointer to s.str
	printf("%p\n", s.str);
	printf("%p\n", &s);
	hexdump(&s, sizeof(s)) ;
	hexdump(&s, sizeof(s)-1) ;

	return 0;

}
