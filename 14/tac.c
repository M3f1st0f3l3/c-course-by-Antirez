#include <stdio.h>
#include <strings.h>
#include <stdlib.h>

/*
 *I want to write a code which executes the cat command on the opposite side
 *
 */

struct line {

	char *s;
	struct line *next;

};

struct line *reverse_lines_from_file(FILE *file, char *buff){
	struct line *head = NULL;
	while(fgets(buff, sizeof(buff), file)){
		struct line *l = malloc(sizeof(struct line)); 
		size_t line_len = strlen(buff);
		printf("%s", buff);
		l->s = malloc(line_len+1);
		for(size_t j = 0; j <=line_len; j++){
			l->s[j] = buff[j];
		}
		l->next = head;
		head = l;
	}


	return head;

}
int main( int arg, char **argv ){

	if(argv[1]==NULL) {
		printf("File not found");
		return 1;
	
	}
	
	FILE *file = fopen(argv[1], "r");
	
	char buff[1024];
	//fgets reads string from a file untill there are no more and returns then a NULL value
	struct line *head; 
	
	while(fgets(buff, sizeof(buff), file)){
		struct line *l = malloc(sizeof(struct line)); 
		size_t line_len = strlen(buff);
		printf("%s", buff);
		l->s = malloc(line_len+1);
		for(size_t j = 0; j <=line_len; j++){
			l->s[j] = buff[j];
		}
		l->next = head;
		head = l;
	}
	while(head != NULL ){
		printf("%s", head->s);
		head = head->next;
	}
	return 0;
}
