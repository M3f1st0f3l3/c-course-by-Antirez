#include <stdio.h>

//The sum function generates three variables when called 
//a and b are the arguments and the third one is the sum the function returns
//When sum return a+b the argument variables are destroyed.
//Since they have no reference they are copied into the function, so wwhe doesn't operate with the true values declared into the main.
int sum( int a, int b){
	//a+b represents an expression (a simple one)
	return a+b ;
}

// The main function is a special one, that doesn't have to be called
// The main function is the step from which the compiler starts the execution
// before it there are only the preprocessor operations
int main(void){
        // This function prints lines in a formatted way.
	
	int a = 10;
	int b = 20;
	int c = a+b;

	// I can declare all the three variables before assignin to them a value
	// Those are named local variables
	// Local variables exists only in the function they are defined in
	
	int d, e, f;
	d = 10;
	e = 20;
	f = 10 + 20;
	printf("Hello, world! %d\n", sum(10, 20));
	printf("Ciao %d \n", c);
	printf("Ciao %d \n", f);

	return 0;
}
