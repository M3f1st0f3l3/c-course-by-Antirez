#include <stdio.h>

int main(void){

	int x = 5; //Solita variabile locale 
	//Ecco ora un puntatore
	int *y = 0; //Meglio mettere l'asterisco vicino alla lettera che definisce la var
		    //Il puntatore è inizializzato a 0, che rappresenta una posizione speciale
		    //detta anche NULL
	printf("%d \n", x);
	printf("%p \n", y);

	return 0;

}
