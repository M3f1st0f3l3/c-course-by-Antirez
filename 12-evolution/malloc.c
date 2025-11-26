#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>

/*
 * Proviamo ad implementare delle stringhe che hanno una lunghezza fissata,
 * la quale viene indicata all'inizio della stringa.
*/

/*
 *La stringa generata vuole avere la forma
 *|LLLL|CCCC|My string
 * e nel mezzo della stringa ci possono essere anche byte nulli
 */

/*Initialize a specific length string with the string in 'init' of length 'len'
 */

/*
 *Update 10/08: aumentare le dimensioni della stringa dalla lunghezza prefissa implementata 
 *in passato.
 */

/*
 *Update 05/09: I want to add the number of times I reference to the string 
 *Update 12/09: We will discuss about code design using this piece of code
 */

//The reference counting is a characteristic of an high level language or a function
//which needs an elevated level of abstraction

/*
 *Now we learned string, so we can do things in a more effective way
 */

struct pls {
	uint32_t len ;
	uint32_t refcount ;
	uint32_t magic ; //Magic is a number which prevents bad reference counting
	char str[] ; //This is a pointer to the eight offset with a variable lenght
};


void ps_init(char *buf, char *init, int len){
	//In questo caso se la lunghezza è maggiore di 255 la stringa sarà troncata
	//(No buffer overflow) -> ora passiamo all'uint32 per avere stringhe con maggiore
	//lunghezza con cui poter lavorare
	
	uint32_t *lenptr = (uint32_t*) (buf-4);
	*lenptr = len ; //Stiamo inserendo la lunghezza nel primo bit
		
	for( int j = 0; j < len ; j++ ){
		buf[j] = init[j] ;
	}	
}

/*Vogliamo stampare la stringa di lunghezza prefissata*/
void ps_print(char *buf){
	struct pls *p = (struct pls *)(buf - sizeof(*p)) ;
	for(uint32_t j = 0; j < p->len; j++ ){
		putchar(p->str[j]); //Rimuovo il più uno perché è cambiata l'intestazione 
				 //della stringa
	}
	printf("\n");
}

char *ps_create(char *init, int len){
	struct pls *p = malloc(sizeof(struct pls)+len+1) ; 
				    //Ci serve un byte in più perché occorre avere spazio
				    //per scrivere la lunghezza della stringa all'inizio
				    //Proviamo ad aggiungere il bit 0 alla fine
				    //Modifichiamo la dimensione a 4 bite + 4 per il 
				    //conteggio
	p->len	= (uint32_t) len;
	p->refcount = 1;
	p->magic = 0xDEADBEEF ;
	
	for( int j = 0; j < len ; j++ ){
		p->str[j] = init[j] ; //We should use memcpy() here
	}
	p->str[len] = 0 ;
	return p->str;	
} //Notice, with this function and with the structure, ps_init is redundant. It can be 
  //commented and nothing will change.

//Ora dovviamo liberare la memoria allocata con malloc
void ps_free(char *s){
	free(s-sizeof(struct pls)) ;
}

//This function controls the state of the string and validate it
void ps_validate( struct pls *p){
	if(p->magic != 0xDEADBEEF){
		printf("Aborted on free error\n");
		exit(1);

	}
}

void ps_release(char *s){
	struct pls *p = (struct pls *)(s - sizeof(*p)) ;

	ps_validate(p) ;

	p->refcount-- ;
	if(p->refcount==0){
		p->magic = 0;
		printf("Current refcount is %d\n", (int)p->refcount);
		ps_free(s);

	}	


}
//Increase the reference count of the stirng object
void ps_retain(char* s){
	struct pls *p = (struct pls *)(s - sizeof(*p)) ;
	if (p->refcount == 0){
		printf("Aborted on retain of illegal string\n");
		exit(1) ;
	}

	p->refcount++;

}

//Return the length of the string in o(1) time
uint32_t ps_len(char *s){
	struct pls *p = (struct pls *)(s - sizeof(*p)) ;

	return p->len ;
}


//Vogliamo essere in grado di effettuare un reference counting, ovvero contare quante volte ci si è riferiti ad una stringa

//La nostra stringa diverrà |LLLL|CCCC|Mystring

char *global_string;

int main(void){

	//Old code.
	//char buf[256] ;
	//char buf_1[256] ;
	//Voglio una funzione che abbia come argomento della funzione il buffer
	//e che abbia una stringa come secondo parametro.
	//Vogliamo altresi' che il bite 00 possa essere incluso anche nel mezzo della stringa
	//senza che la lettura venga interrotta. Per farlo occorre un terzo parametro 
	//rappresentante la lunghezza della stringa
	

	/*ps_init(buf, "Hello World", 11);
	ps_print(buf) ;
	ps_print(buf) ;
	ps_init(buf_1, "Hello\000 world", 12) ;
	ps_print(buf_1) ;
	*/
	//Osserviamo che la nostra funzione funzionerà ugualmente anche in questo caso,
	//ignorando il bit 0 posto da noi 
	
	/*Questo modo di fare ha un serio problema, perché richiede che noi sappiamo quanto
	 * sia lunga la stringa e ciò rende tutto molto complesso e di difficile lavorazione.
	 * */

	/* Proviamo ora a creare una stringa che abbia una lunghrzza prefissata
	 * Questa funzione prenderà il nome di ps_create
	 */

	char *mystr = ps_create("Hello WorldHello WorldHello World", 33);
	global_string = mystr;
	ps_retain(mystr);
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

	printf("%s\n", mystr);
	printf("%d\n", (int)ps_len(mystr));
	ps_release(mystr);
	printf("%s\n", global_string);
	ps_release(mystr) ;
	ps_release(mystr) ;

	//This can be seen as a manual way to use the memory but without having to use malloc
	//every single time.

	return 0;
}
