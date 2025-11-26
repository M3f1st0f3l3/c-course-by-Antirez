#include<stdlib.h>
#include<stdio.h>


/*
 *In this second file, we will construct a struct which defines our fraction
 *
 */

struct frac {
	int num;
	int den;

};

/*
 *This function prints the numerator and denominator of a fraction as n/d
 * */
void printfrac(struct frac *f){
	/*When you refers to the elements of a struct via pointers you have to use the arrow instead of the dot*/
	printf("%d/%d \n", f->num, f->den) ;
}

/*
 *
 *Add a method to simplify to the maximum the fraction
 *We will continue the division untill there is no more 
 *possibility of dividing by a common divisor
 */

void simplify_frac(struct frac *f){
	for(int d = 2; d <= f->num && f->den; d++){
		while( f->num%d==0 && f->den%d==0 ){
		   f->num /= d;
		   f->den /= d;
		} 
	}
}

/*
 *This function generates the fraction as an array of two elements, checking for malloc 
 *operativity
 * */
struct frac *create_frac(int num, int den){
	struct frac *f = malloc(sizeof(int)*2);
	if(f == NULL ) return NULL;

	f->num = num;
	f->den = den;

	simplify_frac(f);

	return f;
}


int main(void){

	struct frac *f1 = create_frac(2, 3);
	printfrac(f1) ;

	struct frac *f2 = create_frac(10, 20);
	printfrac(f2) ;

	return 0;

}
