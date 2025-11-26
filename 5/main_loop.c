#include <stdio.h>

void conta(int start, int end){
	printf( "%p %p \n", &start, &end);
	if( start > end ) return ;
	printf("%d\n", start);
	conta( start + 1, end);
}
int main(void){
	int i = 0;

        again:
	printf("%d\n", i);
	i++;
	if (i < 10) goto again;
	//Quanto scritto su è simile ad un ciclo while, infatti
	
	i = 0; 
	while( i < 10 ){
		//Posso entrare in questo ciclo solo se la condizione è verificata  
		printf("%d\n", i) ;
		i++;
	}

	//Posso ricreare questo programma usando il goto
	i = 0;
	loop:
	if(i < 10) goto enter_loop;
	goto next;
	enter_loop:
		printf( "%d\n", i );
		i++;
		goto loop;
	next:

	//E' come se avessimo usato un blocco virtuale
	//Esempio di un loop infinito usando goto e un linguaggio che salta da una riga a un'altra
	//l10: printf("Ciao\n");
	//l2i0: goto l10;
	//Si può fare tutto usando la ricorsione?
	//Proviamo a definire una funzione chiamata conta, che conterà da 0 a 9
	//
	printf("\n") ;	
	conta(0,9);

	//Questo modo di chiamare le funzioni è inefficiente
	return 0;
}


