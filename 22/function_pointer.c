#include <stdio.h>
#include <math.h>
#include <stdlib.h>
#include <limits.h>


void hello(void){
	printf("Hello!\n");
}

void baubau(void){
	printf("Baubau\n");
}

void call_n_times(int n, void(*f)(void)){
	while(n--){
		f();
	}
}

double derivative(double(*f)(double), double x){
	return (f(x+0.001)-f(x))/0.001;
}

/*
 *Our numbers are of the kind
 * 00001111111111....
 *
 */
int compare_integers(const void *a, const void *b){
    const int *ap = a; //Pointer to a
    const int *bp = b; //Pointer to b
    //return ap[0] - bp[0]; //We use this method because qsort interprets greather than as
			  //a positive integer, a negative value if a < b and 0 if they are
			  //equals. But this approach has problems with bigger numbers, 
			  //because it can have overflows
			  //
   if(ap[0]>bp[0]) return 1;
   else if (ap[0] < bp[0]) return -1;
   else return 0;
}
int main(void){
	//The pointeer to a function can be defined as
	int (*myf)(void);
	myf = main ; //I can also call myf as it is the main function
	printf("%p\n", main);
	printf("%p\n", myf); //This will return the same memory address of main
	//main(); //This will be an endless loop and we will have segfault when we complete
		//the available space in the stack

	void (*f)(void);

	f = hello;
	f();
	f = baubau;
        f();

	call_n_times(5, hello);
	call_n_times(6, baubau);

	double arg = 3.0;
	double d = derivative(log, arg);
	printf("%f \n",d );


	//Now lets use those function pointer to a sorting algorithm
	
	int a[10];
	for(int j=0; j < 10; j++){
		a[j]=rand() & 15; //rand() è di tipo deterministico. Per impostare un seed
				  //occorre utilizzare srand() e magari utilizzare come seed
				  //il tempo in millisecondi
	}

	a[0] = INT_MIN;
	a[1] = INT_MAX;
	for(int i = 0; i < 10; i++){
		printf("%d ", a[i]);
	}
	printf("\n");
	//We can use qsort to order integers
	
	qsort(a, 10, sizeof(int), compare_integers);
	for(int i = 0; i < 10; i++){
		printf("%d ", a[i]);
	}
	printf("\n");


	return 0;

}
