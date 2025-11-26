#include <stdio.h>


// In c l'indentazione serve solo all'essere umano per capire meglio com'è scritto il codice
// una migliore indentazione rende il codice maggiormente leggibile
// "Come indentiamo dice tanto di noi"


void clear(void){
   printf("\033[H");
}

int main(void){
   clear() ;
   printf("Hello World\n");
   return 0;
}
