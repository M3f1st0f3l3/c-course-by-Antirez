#include <stdio.h>

//scriviamo una funzione che incrementi y
void incr(int *p){
	*p= *p +1;
	p[0] = p[0] +1;
}
int main(void){

	int x = 5; //Solita variabile locale 
	//Ecco ora un puntatore
	int *y = 0; //Meglio mettere l'asterisco vicino alla lettera che definisce la var
		    //Il puntatore è inizializzato a 0, che rappresenta una posizione speciale
		    //detta anche NULL
	//Devo sempre specificare il tipo, anche se il puntatore specifica solo 
	//l'indirizzo di memoria
	printf("x was %d \n", x);
	printf("%p \n", y);

	y = &x; //Quanto detto è valido solo perché sto assegnando ad y il valore di x
		//tramite referenza &

	printf("x is stored at the address: %p \n", y);

	*y = 10; //Sto dicendo di immagazzinare 10 all'indirizzo di memoria che ho assegnato
		 //a y, che deve comunque essere un intero.
		 //* si chiama operatore di assegnamento

	printf("x now is %d \n", x);
	//Il trucco sta nel fatto che abbiamo associato ad x la posizione in memoria di y
	//Quindi condividendo i due la stessa poszione in memoria, se cambio il valore
	//registrato per y, lo farò anche per y
	
	//Potrei usare anche la sintassi y[0]=10, perché in c vi è una correlazione
	//fra puntatori ed array
	
	y[0] = 11;
	printf("x now is %d \n", x);

	incr(y);
	incr(y);
	incr(&x);
	printf("x now is %d \n", x);



	return 0;

}
