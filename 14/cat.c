#include <stdio.h>
#include <stdlib.h>
#include <string.h>

int main(int argc, char **argv ){

	if(argv[1]==NULL){
		printf("Argument not provided\n");
		return 1;
	}

	FILE *file;

	file = fopen(argv[1], "r");

	char buff[1024] ;
	while(fgets(buff, sizeof(buff), file)){
			printf("%s", buff) ;
			}

	fclose(file);
	return 0;

}
