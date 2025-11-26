#include<stdlib.h>
#include<stdio.h>
/*
 *This function prints the numerator and denominator of a fraction as n/d
 * */
void printfrac(int *frac){

	printf("%d/%d \n", frac[0], frac[1]) ;
}

/*
 *
 *Add a method to simplify to the maximum the fraction
 *We will continue the division untill there is no more 
 *possibility of dividing by a common divisor
 */

void simplify_frac(int *frac){
	for(int d = 2; d <= frac[0] && frac[1]; d++){
		while( frac[0]%d==0 && frac[1]%d==0 ){
		   frac[0] /= d;
		   frac[1] /= d;
		} 
	}
}

/*
 *This function generates the fraction as an array of two elements, checking for malloc 
 *operativity
 * */
int *create_frac(int num, int den){
	int *frac = malloc(sizeof(int)*2);
	if(frac == NULL ) return NULL;

	frac[0] = num;
	frac[1] = den;

	simplify_frac(frac);

	return frac;
}


int main(void){

	int *f1 = create_frac(2, 3);
	printfrac(f1) ;

	int *f2 = create_frac(10, 20);
	printfrac(f2) ;

	return 0;

}
