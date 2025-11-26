#include<stdio.h>
#include<ctype.h>


#define HEXDUMP_CHARS_PER_LINE 16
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
			printed_offset = j+1 ;
		}
	}

}

int main(void){
	FILE *fp = fopen("main_read.c", "r") ;
	if (fp==NULL)  {
		printf("Unable to open the file");
		return 1;
	}

	char buf[32] ;

	size_t nread; 
	while(1){	
		nread = fread(buf,1, sizeof(buf), fp);
		//printf("%zd\n", nread) ;
		if(nread == 0) break;
		hexdump(buf, sizeof(buf));
	}
	fclose(fp);
}
