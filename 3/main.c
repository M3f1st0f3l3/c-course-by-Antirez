#include <stdio.h>
#include <limits.h>
#include <stdint.h> //include dei tipi avanzati
/* 
 * Questa lezione si concentra sul tipo intero 
 * Il tipo di int può variare da piattaforma a piattaforma
 * il prefisso unsigned rende l'int senza segno
 * Per conoscere la dimensione dell'int sulla piattaforma usata possiamo usare la funzione sizeof()
 * Il tipo int in questo caso ha a disposizione 4 bytes, il che significa che può raggiungere tutti i valori da -2^31 a 2^31-1 (poiché va incluso lo zero).
 * Nel caso delle variabili unsigned invece il limite è posto a [0, 2^32-1]
 * */

int main(void){
   // uint64_t z ; rappresenta un intero senza segno a 64 bit
   // size_t y ; Fa riferimento alla size di un array 
   //intptr_t p ; Ci assicura che l'intero punti ad un puntatore
   char c = 1 ;// intero 8 byt, 1 byte. -> rappresenta il modo in cui vengono rappresentate le stringe 
   short s = 2000; // 16 bit, 2 byte. -> utile se so che per date operazioni lavorerò con numeri molto piccoli
   int x = 5; // 4 byte-> 32 bit
   long l = 10; // 8byte -> 64 bit (dipende dalla lunghezza della parola del processore. Se sarà a 64 bit, allora long avrà 8byte)

   printf("Hello, world: int is %lu bytes\n", sizeof(x)) ;
   printf("Int min %d and int max %d\n", INT_MIN, INT_MAX);
   printf("Long is %lu bytes\n", sizeof(l));
   return 0;
}
