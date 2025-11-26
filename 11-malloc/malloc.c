#include <stdio.h>
#include <stdlib.h>

/*
 * Proviamo ad implementare delle stringhe che hanno una lunghezza fissata,
 * la quale viene indicata all'inizio della stringa.
*/

/*
 *La stringa generata vuole avere la forma
 *|L|My string
 * e nel mezzo della stringa ci possono essere anche bit nulli
 *
 *
 */

/*Initialize a specific length string with the string in 'init' of length 'len'
 */
void ps_init(char *buf, char *init, int len){
	//In questo caso se la lunghezza è maggiore di 255 la stringa sarà troncata
	//(No buffer overflow)
	
	unsigned char *lenptr = (unsigned char*) buf;
	*lenptr = len ; //Stiamo inserendo la lunghezza nel primo bit
	
	for( int j = 0; j < len ; j++ ){
		buf[j+1] = init[j] ;
	}	
}

/*Vogliamo stampare la stringa di lunghezza prefissata*/
void ps_print(char *buf){
	unsigned char *lenptr = (unsigned char*) buf ;
	for(int j = 0; j < *lenptr; j++ ){
		putchar(buf[j+1]);
	}
	printf("\n");
}

char *ps_create(char *init, int len){
	char *buf = malloc(1+len+1) ; //Ci serve un byte in più perché occorre avere spazio
				    //per scrivere la lunghezza della stringa all'inizio
				    //Proviamo ad aggiungere il bit 0 alla fine
	unsigned char *lenptr = (unsigned char*) buf;
	*lenptr = len ; //Stiamo inserendo la lunghezza nel primo bit
	
	for( int j = 0; j < len ; j++ ){
		buf[j+1] = init[j] ;
	}
	buf[len+1] = 0 ;
	return buf;	
}

/*Return the pointer to the null terminated c string embedded inside of our PS string*/
char *ps_get_c_string(char* s){
	return s+1 ;
}

int main(void){
	char buf[256] ;
	char buf_1[256] ;
	//Voglio una funzione che abbia come argomento della funzione il buffer
	//e che abbia una stringa come secondo parametro.
	//Vogliamo altresi' che il bite 00 possa essere incluso anche nel mezzo della stringa
	//senza che la lettura venga interrotta. Per farlo occorre un terzo parametro 
	//rappresentante la lunghezza della stringa
	

	ps_init(buf, "Hello World", 11);
	ps_print(buf) ;
	ps_print(buf) ;
	ps_init(buf_1, "Hello\000 world", 12) ;
	ps_print(buf_1) ;
	//Osserviamo che la nostra funzione funzionerà ugualmente anche in questo caso,
	//ignorando il bit 0 posto da noi 
	
	/*Questo modo di fare ha un serio problema, perché richiede che noi sappiamo quanto
	 * sia lunga la stringa e ciò rende tutto molto complesso e di difficile lavorazione.
	 * */

	/* Proviamo ora a creare una stringa che abbia una lunghrzza prefissata
	 * Questa funzione prenderà il nome di ps_create
	 */

	char *mystr = ps_create("Hello WorldHello WorldHello World", 33);
	ps_print(mystr);

	/*
	 *In questo caso se usassimo la funzione printf per la nostra stringa avremmo un 
	 * effetto casuale all'inizio dovuto all'interpretazione nel vocabolario ascii del
	 * primo bit che stamperemo.
	 * Nel caso \11 si ha ad esempio un tab verticale.
	 * Possiamo anche scegliere di aggiungre un bit a 0 alla fine per non avere problemi
	 * con la funzione printf
	 */

	printf("%s\n", mystr);

	/*
	 *Costruiamo una stringa di questo che abbia la sua lunghezza come primo bit 
	 *e che non bbia problemi con printf
	 *
	 */

	printf("%s\n", ps_get_c_string(mystr));


	free(mystr);

	return 0;
}
