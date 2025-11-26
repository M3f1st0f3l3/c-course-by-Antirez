#include <stdio.h>
#include <string.h>
#include <limits.h>
struct foo{
	int i;
	unsigned char a[4];
};

/*IIIIAAAA 
 *Non c'è padding di bit per come abbiamo strutturato la struct
 * */


/*La keyword union ci permette di far iniziare degli array allo stesso offset*/

struct zap{
	union{
		int i;
		unsigned char a[4];
	}; //La union potrebbe anche essere specificata con un nome, ma spesso si 
	   //preferisce lasciarla 'trasparente'
};

/*Esploriamo ora il concetto di bitfiedl*/

struct bitf{
	unsigned char a:5; //La sintassi a:4 specifica che userò solo 4 bit per la variabile
	unsigned char b:4;
	unsigned char c:8;
	int d:8; //Con gli interi non ho modo di sapere quanti bit verranno assegnati alla
		 //parte positiva o negativa
};

/*Questa specificazione dipende dall'allineamento delle variabili e dal loro offset.*/

int main(void){
	struct foo f={10, {1, 2, 3, 4}};
	printf("%d %d \n", f.i, f.a[2]) ;

	struct foo g;
	g.i = 10;
	memcpy(g.a, "abcd", 4);
	printf("%d %d \n", g.i, g.a[3]);

	struct zap z;

	z.i = -1 ;
	printf("%d [%d, %d, %d, %d]\n",z.i,  z.a[0], z.a[1], z.a[2], z.a[3]);

	struct bitf b;
	b.a  = 17;
	b.b  = 2;
	b.c = 3;
	printf("%lu \n", sizeof(b));

	printf("%d, %d, %d \n", b.a, b.b, b.c);

	return 0;
}
