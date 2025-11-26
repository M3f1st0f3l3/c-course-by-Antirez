#include <stdio.h>
#include <fcntl.h>
#include <unistd.h>
#include <errno.h>

/*
 * In questa lezione vedremo le chiamate di sistema per sistemi unix standardizzati
 * posix. Queste possono essere comuni sia a mac os che linux, grazie alla loro 
 * standardizzazione. Ciò permetterebbe dunque ad un codice di girare sia su mac os
 * che su linux, ad esempio, rispettando tale standard.
 *
 * Il codice che noi compiliamo lavora nello user space e non nel kernel, quindi quel che 
 * può trattenere non è un file ma un numero.
 *
 * Vogliamo provare a scrivere una chiamata di sistema da 0.
 */

int main(void){
	int fd = open("syscall.c", O_RDONLY) ;
	printf( "Error number is %d\n", errno);
	if(fd == -1){
		perror("Unable ot open file");
		return 1;
	}

	char buf[64] ;
        ssize_t nread ; //Con ssize_t indichiamo una variabile size_t con segno
	while(1){
		nread = read(fd, buf, sizeof(buf)); //In questo caso usiamo la chiamata di 
						//sistema read
		if(nread == -1){
			printf("Unable to read the file \n") ;
			return -1;
		}
		if(nread == 0) break ;
		printf("%s\n", buf) ;
	}	

	close(fd);
	return 0;
}
