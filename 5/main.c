//La keyword if è la più importante scelta condizionale
//

#include <stdio.h>

int main(void){
	int i = 5;
	//Il blocco dopo l'if viene eseguito se la condizione descritta viene verificata
	//Altrimenti verrà eseguito il blocco dopo l'else
	//nota: con blocco si intende tutto il codice in parentesi graffa { }
	if ( i > 5){
		printf("i > 3\n");
	} else {
		printf("i < 3\n");
	}
	//Se c'è un solo comando da eseguire dopo l'if, si può anche evitare di usare la nozione di blocco
	//Ad esempio
	if(i < 6 ) printf("i < 5 \n");	
	//Cos'è un blocco? E' un ambiente nel codice dove posso dichiarare delle variabili e funzioni che vivranno solo in quel blocco
	//posso usarne uno anche senza usare if, while e for
	//Ad esempio
	{	
		int j = 5;
		printf("j is %d\n", j);
	}
	{	
		int i = 6;
		//Con la sintassi %p e &i stampiamo l'indirizzo di memoria della variabile i
		printf("i is %d\n and it's memory position is %p with size %zu \n", i, &i, sizeof(i) );
	}
	{	
		int i = 6;
		//Con la sintassi %p e &i stampiamo l'indirizzo di memoria della variabile i
		printf("i is %d\n and it's memory position is %p with size %zu \n", i, &i, sizeof(i) );
	}

	printf("i is %d\n and it's memory position is %p  with size %zu\n", i, &i, sizeof(i) );

	//In questo caso stamperò due i diverse poiché la i definita nel blocco è una variabile different eda quella definita in precedenza

	return 0;
}
