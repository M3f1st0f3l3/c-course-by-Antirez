#include<stdio.h>

/*
 *In this lesson we will observe how typedef function and we will use structures to explain
 *new concepts
 *typedef is a c keyword.It can be used to specify a new type of variable.
 *For example it can be used to describe a certain type of error
 */

typedef int errorcode ; //Using typedef let me define errorcode as a variable. So I can use
			//the errorcode word and avoid writing int

int foo(void){
	return -100;
}

/*Typedef can really help with structures*/

typedef struct {
	int n;
	int d;
} fract ; //We are declaring the name of the structure after its definition because we
	  //are using typedef and we only want to link fract to such structure

typedef fract *fractptr ;//Now I am using fractptr with typedef to establish a pointer 
			//to such structure

int main(void){
 	errorcode a = 10;
	printf("%d\n", a);
	fract f;
	f.n = 10;
	f.d = 20;

	printf("%d/%d\n", f.n, f.d);

	fractptr frac = &f ;

	printf("%d/%d\n", frac->n, frac->d);

	return 0;
}
