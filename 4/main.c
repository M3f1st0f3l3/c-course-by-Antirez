#include <stdio.h>

int main(void){

   char c = 10 ;
   //In printf se usiamo il segnaposto %d possiamo aggiungere dopo la virgola un intero

   printf("Hello World %d \n", c);

   //in questo caso il char viene promosso ad int

   char d = 'a' ;
   printf("Hello World %d \n", d);

   //Il char può contenere solo un simbolo fra gli apici e quando andiamo ad effettuare questa stampa, ad essere stampato a schermo è la sua posizione numerica nella tabella asci
    
   char e = 'A' ;
   printf("Hello World %d \n", e);


   printf("%s \n", "Hello World"); // in c il segnaposto %s è per le stringhe
				   
   printf("%c \n", 65) ;
   //Se metto un numero e chiedo venga stampato un carattere, il compilatore prenderà il carattere corrispondente dalla tabella ascii di quella posizione
   

   //Iniziamo con gli array
   //Ciò che è fra parentesi graffa è il contenuto dell'array mentre nella parentesi quadra mettiamo la definizione dell'array con la sua dimensione
   int a[5] = {10, 5, 8, 99, 0} ;

   printf("%d %d %d \n", a[0], a[2], a[4]);

   //In c le stringhe non sono altri che degli array di char
   //Lo zero in c indica la fine di una stringa
   //Infatti lo 0 è anche detto null terminator
   //Gli array di char sono solitamente array di byte
   char str[7]={'h', 'e', 'l', 'l', 'o', '!', 0, 'o'} ;
   printf("%s \n", str);
	
   int i = 0;

   while (str[i]!=0) {
   	printf("%c", str[i]);
	i++;
   }
   printf("\n");
   //Infatti in questo caso la stampa si fermerà al punto esclamativo

   char str2[6]="Hello";
   printf("Hello World: %s %s \n", str, str2);

   //Nella definizione di una stringa fatta in questo modo, posso anche evitare di specificare la dimensione dell'array, così che il sistema possa decidere lui quanti elementi avere nell'array
   //

   char str3[]="Hello";

   printf("%s, size: %lu \n", str3, sizeof(str3));

   //sizeof funziona a runtime
   //
   

   str3[3]=65;

   printf("%s, size: %lu \n", str3, sizeof(str3));

   //Posos in questo modo modificare gli elementi di una stringa
   
   str3[3]=65;
   str3[3]++;

   printf("%s, size: %lu \n", str3, sizeof(str3));


   return 0;

}
