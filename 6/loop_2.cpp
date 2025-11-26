#include <stdio.h>

void conta_vanilla(int start, int end){
	if( start > end) return;
	printf("%d\n", start) ;
	conta_vanilla(start+1, end);

}

void conta(int start, int end){
iterate:
	if(start > end) return;
	printf("%d %p \n", start, &start);
	start = start + 1 ;
	goto iterate ;

}

//Una funzione conta definita in questo modo è più efficiente, perché utilizzerà sempre la 
//stessa quantità di memoria, al contrario dell'iterazione semplice.


int main(void){
	conta(0, 9);

	//Quanto visto può essere direttamente svolto con un while loop
	//
	int i = 0;
	while (i < 10){
		printf("%d \n", i);
		i++ ;
	}

	// Oppure possiamo usare un for loop
	// Il ciclo for può essere visto come un ciclo while mascherato
	

	for( i = 0; i < 9 ; i++ ){
		printf("%d\n", i);
	}

	// Posso anche riscrivere il ciclo senza la condizione centrale, usando un break
	
	for( i = 0; ; i++ ){
		if( i >= 10 ) break ; 
		printf("%d\n", i);
	}

	//Posso anche dichiarare una variabile direttamente nel ciclo for. In quel caso
	//la variabile esisterà solo nell'ambiente del ciclo e non al di fuori
	
	for ( int j = 0; j <= 9 ; j++ ){
		printf("J is %d\n", j) ;
	}

	//A volte può essere utile conoscere il valore dell'indice incrementato al di fuori 
	//del ciclo
	
	//Esempio
	
	int a[] = {1, 5, 8, 4, 9, 0};

	for( i = 0; a[i]!=0; i++){
		if(a[i]==8) break;
	}

	if( a[i] == 0 ){
		printf("Non trovato \n");
	} else {
		printf("Trovato \n");
	}

	//Un altro tipo di loop è rappresentato dal do - while, che è un oggetto che 
	//compie un'azione mentre una condizione è verificata
	
	/*do {
	
	} while () ;
	*/

	//Di solito questo oggetto può essere implementato normalmente in un while. 
	//Usando una struttura tipo while(1) e aggiungendo una condizione di break
	//
	
	//Ulteriore oggetto importante è lo switch
	
	i = 5; 

	switch(i) {
	
		case 5: 
		{
			int k = 16;
			printf("E' un cinque (%d) \n", k); 
		       	break;
		}
		case 6: printf("E' un sei \n"); break;
		default: printf("Qualche altro numero \n"); break;	
	
	}

	//Questo stesso andamento può essere ottenuto usando degli if e degli else if
	//Se non metto un dei break negli switch, è come se non dicessi quando è finito 
	//un caso
	//Negli switch non si possono dichiarare delle variabili, a meno di non definire 
	//un blocco

	return 0;
}
