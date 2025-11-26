#include <stdio.h>


int main(void){

	char str_1[] = "aabb"; //Puntatore a una stringa: in c array e puntatori sono eq.
	short *s = (short*)str_1; //In questo caso sto asegnando a s l'indirizzo di memoria
			       //di str
	printf("%d %d\n", s[0], s[1]) ; //In questo caso verrà stampato il numero legato 
					//alla ascii table di a e b in decimale
	
	char str_2[] = { 1, 1, 2, 2 };
	short *t = (short*)str_2 ;
	printf("%d %d\n", t[0], t[1]) ;

	//Abbiamo visto come stampare i caratteri una stringa
	
	char str_3[] = "Hello0000123"; //Ricordiamo che il char è sempre un tipo numerico
	char *p = str_3 ;

	while(*p){
		printf("%c=%d ", *p, *p) ;
		p++;
	}

	//Il while non si fermerà finché non incontrerà lo zero che contraddistingue la 
	//fine degli array di char.
	//Non contano gli zeri inseriti da noi, poiché quelli sono interpretati come caratteri
	//Per poter far terminare ad un certo punto il nostro ciclo,
	//occorrerà adoperare uno zero in ottale \0000
	
	//Esempio:
	
	char str_4[] = "Hello\0000123"; 
	char *q = str_4 ;
	printf("\n");
	while(*q){
		printf("%c=%d ", *q, *q) ;
		q++;
	}


	char str_5[] = "\017Hello\000012300000"; 
	char *r = str_5 ;
	int len = *r++ ; //Conterrà il numero di byte di r
	printf("My string length is %d\n", len);

	for(int j = 0; j < len; j++){
		putchar(r[j]);	//Il termine \0000 non verrà stampato da putchar
				//In questo caso ho implementato una stringa con una 
				//lunghezza prefissa data dal prefisso. Infatti int
				//in questo caso leggerà \017, che è 15.	
	}


	


	return 0;
}




/*
 * Info sul secondo print
 * Se ho un numero ad otto bit, ovvero un char, avrò
 * |76543210|
 * Ogni bit sarà legato ad una potenza di due crescendo da sx verso dx
 *
 * Con 8 bit posso rappresentare dei numeri positivi, ad esempio, che vanno 
 * da 0 a 2^8-1 -> [0, 255]
 *
 * Nel caso di una stringa avrò dei byte: 01 01, dove entrambi possono assumere valori
 * fra 0 e 255. Ovvero ogni bit varrà 2^8
 *
 * In questo caso il secondo print stamperà
 *
 * 1*256+1 e 2*256+2
 *
 */
