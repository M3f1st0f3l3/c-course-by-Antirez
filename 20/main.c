#include <stdio.h>
#include <unistd.h>
#include <string.h>
#include <fcntl.h>
#include <sys/mman.h>

/*
 * Includiamo unistd.h perché vogliamo usare la funzione sleep
 */

int main(void){
	//printf("Hello World\n");
	//sleep(3); //Questa funzione può essere usata per eseguire un multitasking 
		  //su un numero inferiore di core rispetto alle task
	/*
	 *In alcuni casi l'attesa potrebbe avvenire prima della stampa, per via del
	 *buffering
	 */


	char *mystr = "Hello World";
	size_t len = strlen(mystr);
	for(size_t j = 0; j < len; j++){
		//write(STDOUT_FILENO, mystr+j, 1);
		putchar(mystr[j]);
		fflush(stdout);
		usleep(100000); //usleep funziona in microsecondi
	}
	printf("\n");

	
	//sleep(3);
	//Se rimuovo le componenti relativi ad unistd starò scrivendo in ansi c.
	//Questo mi garantisce portabilità.
	//Questo però impedisce di usare delle funzioni avanzate.
	int fd = open("main.c", O_RDONLY);
	printf("Open file descriptor %d\n", fd);

	void *mem = mmap(NULL, 100, PROT_READ, MAP_FILE|MAP_SHARED,fd, 0);
	printf("File mapped at %p\n", mem);

	//void * è un tipo di memoria non typizzato, quindi posso assegnarlo arbitrariamente
	//ad un tipo senza ricevere errori
	
	char *s = mem;

	for(int j=0; j<10; j++){
		printf("s[%d]=%c\n", j, s[j]);
	}

	return 0;
}
