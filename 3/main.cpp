#include <iostream>

void clear(void){

	std::cout << "\033[H" ;

}

int main(void){

	clear();
	return 0;
}
