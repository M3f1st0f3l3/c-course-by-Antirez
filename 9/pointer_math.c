#include <stdio.h>


void incr(int *p){
	printf("Before incr %d \n", *p);
	*p = *p + 1;
}

int main(void){

	int x = 5;
	incr(&x);
	int *y = &x ;
	printf( "After incr %d \n, at the position %p \n", x, &x );
	printf("X live in %p \n", y);

	//x and y will occupy the same memory address
	//Accedere casualmente ad un indirizzo di memoria può essere un layer
	//di sicurezza in più
	//
	
	//Definiamo ora una variabile che fa da puntatore ad un puntatore

	int **z = &y;
	printf( "x is stored in %p and y is stored in %p\n", y, z);
	printf("%d ,%d, %d \n", (int)sizeof(x) , (int)sizeof(y), (int)sizeof(z));

	/* We discovered that our pointer are 64bit, or 8byte */

	//Una stringa è un array di character, quindi possiamo accedere al suo
	//indirizzo di memoria. Ma essendo una stringa un array di caratteri,
	//anche usando printf e %p posso accedere alla posizione di meoria dell'array
	char mystr[] = "Hello World";
	char *p = mystr;
	printf("At %p I can see my string: %s\n", mystr, mystr) ;
	printf("%c%c\n", p[0], p[1]);
	//Si possono anche stampare singolarmente gli elementi di un puntatore di char
	//Con la notazione *p posso accedere solo al primo elemento dell'array, 
	//mentre posso scegliere la posizione dei miei char nell'array usando le parentesi []
	//E' però possibile accedere ad elementi successivi dell'array usando la 
	//notazione *(p+1), poiché semplicemente starei incrementando la poszione di memoria
	//alla quale voglio accedere
	
	printf("%c%c\n", *p, *(p+1)) ;

	//Nuovo esempio, proviamo ad eccedere il limite di dimensione di una variabile
	//e vediamo cosa succede
	//In questo caso stiamo anche assegnando due variabili differenti fra di loro
	
	char str[] = "AABBCCDDEEF";
	short *P = (short*)str; //Gli short però possono andare solo da -128 a +127 (poiché c'è lo 0)
	//Cosa accade se incremento il puntatore?
	P++; //In questo caso avrò la posizione 66+66*256, poiché l'aritmetica dei puntatori
	     //quando si incrementa o decrementa un puntatore di 1, questo numero verrà
	     //moltiplicato per la grandezza di base del puntatore, che nel caso degli 
	     //short è 2 byte
	P += 3;
	printf("%d\n", *P );
	//Il numero che stampo è l'equivalente in numeri a 16bit dei byte rappresentati
	//
	//Vediamo che stmaperemo lo stesso risultato se stampiamo P[4]
	//
	
	printf("%d\n", P[4] );


	//Posso usare l'aritmetica dei puntatori per eseguire loop con essi, sapendo che
	//ogni stringa termina con uno 0
	
	char *s = str;
	printf( "At the beginning s in %p\n", s );
	while(*s!=0){
		putchar(*s) ;
		s++;
	}
	printf("\n");
	printf( "At the end s is %p \n", s );

	return 0;
}
