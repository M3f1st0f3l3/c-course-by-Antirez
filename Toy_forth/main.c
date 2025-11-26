#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <ctype.h>
#include <string.h>
#include <assert.h>


/*In this script we want to achieve an interpreter for the forth programming language
 *This is a stack based programming language
 *For example, the line
 * 5 5 + 
 * will add two 5 to the stack and then it will sum them and will add the resulting sum in the
 * stack.
 *
 * We can obtain the same result as
 * 5 dup +
 *
 * where dup is a function which takes the top value in the stack, copy it and adds it to the stack. So when we write 
 * 5 dup 
 * our stack will be 5 5. So the '+' will be act as in the previous case.
 *
 * We will consider the strings in the stack using the "". And we will introduce function as 
 * strlen, which returns the length of a string and print, which will print the top
 * value in the stack.
 *
 * we can use squared bracket to underline subroutines and so on. Like 
 * [dup +] [dup +] [10 20 <] if 
 * and so on. If the last condition is true, the bracket on the left will be executed,
 * otherwise we will execute the second. We can also modify the if structure:
 * [10 20 <]
 * 	[dup +] 
 * 	[dup +] if else ... 	 
 *
 * */

#define TFOBJ_TYPE_INT 0
#define TFOBJ_TYPE_STR 1
#define TFOBJ_TYPE_BOOL 2
#define TFOBJ_TYPE_LIST 3
#define TFOBJ_TYPE_SYMBOL 4

/* ================================ Data structures ====================================== */
// We define a toy forth object
typedef struct tfobj{
	int refcount; //Reference counting
	int type; //TFOBJ_TYPE_*
	union {
		int i;
		struct {
		  char *ptr;
		  size_t len;
		  int quoted; 
		} str;
		struct {
			struct tfobj **elmnt;//A pointer to a pointer of type tfobj
			size_t len;
		} list;
	};
} tfobj; //We are using typedef to not have to write struct each time


/*
 *We also want to recognize strings like "5 5 dup" and returns tfobj
 *
 * */


typedef struct tfparser{
	char *prg; //The program to compile into a list
	char *p; //Next token to parse
} tfparser;



/*Function table entry: each of this entry represents a symbol name associated with a 
 * function implementation. */
struct FunctionTableEntry{
	tfobj *name;
	void (*callback) (tfctx *ctx, tfobj *name);
	tfibj *user_list;
};

struct FunctionTable{
	struct FunctionTableEntry **func_table;
	size_t func_count;
};

/* Our execution context. */
typedef struct tfctx{
	tfobj *stack;
	struct FunctionTable *functable;
} tfctx;

/*Note that we choose to not use a linked list for its cache management*/

/* ============================= Object related functions =============================== */

void *xmalloc(size_t size){
	void *ptr = malloc(size) ;
	if (ptr == NULL){
		fprintf(stderr, "Out of memory allocating %zu bytes \n", size);
		exit(1);
	}
	return ptr;
}


void *xrealloc(void *oldptr, size_t size){
	void *ptr = realloc(oldptr, size);
	if (ptr == NULL){
		fprintf(stderr, "Out of memory allocating %zu bytes \n", size);
		exit(1);
	}
	return ptr;

}

/* ============================= Object related functions =============================== */
/*Allocate and initialize a new Toy Forth object. */

tfobj *createObject(int type){
	tfobj *o = xmalloc(sizeof(tfobj));
	o -> type = type;
	o -> refcount = 1;
	return o;
}

tfobj *createStringObject(char *s, size_t len){ 

	tfobj *o = createObject(TFOBJ_TYPE_STR);
	o -> str.ptr = xmalloc(len+1) ; //This line automatizes the memory allocation 
	o -> str.len = len ;
	memcpy(o->str.ptr, s, len) ;
	o->str.ptr[len]=0 ;
	return o;
}

tfobj *createSymbolObject(char *s, size_t len){
	tfobj *o = createObject(TFOBJ_TYPE_SYMBOL);
	o -> str.ptr = xmalloc(len+1) ; //This line automatizes the memory allocation 
	o -> str.len = len ;
	memcpy(o->str.ptr, s, len) ;
	o->str.ptr[len]=0 ;	
	return o;
}

tfobj *createIntObject (int i){
	tfobj *o = createObject(TFOBJ_TYPE_INT);
	o -> i = i ;
	return o;
}

tfobj *createBoolObject (int i){
	tfobj *o = createObject(TFOBJ_TYPE_BOOL);
	o -> i = i ;
	return o;
}


void printObject(tfobj *obj){
	switch(obj->type){
	case TFOBJ_TYPE_INT:
		printf("%d", obj->i);
		break;
	case TFOBJ_TYPE_LIST:
		printf("[");
		for(size_t j=0; j < obj->list.len; j++){
			tfobj *ele = obj->list.elmnt[j];
			printObject(ele);
			if(j != obj -> list.len-1)
				printf(" ");
		}
		printf("]\n");
		break;
	case TFOBJ_TYPE_STR:
		printf("\"%s\"", obj->str.ptr);
		break;
	case TFOBJ_TYPE_SYMBOL:
		printf("%s", obj->str.ptr);
		break;
	default:
		printf("?");
		break;

	}

}


/* Free an object and all the other nexted objects. */
void freeObject(tfobj *obj){
	switch(obj->type){
	case TFOBJ_TYPE_LIST:
		for(size_t j=0; j < obj->list.len; j++){
			tfobj *ele = obj->list.elmnt[j];
			release(ele);
		}
		break;
	case TFOBJ_TYPE_STR:
	case TFOBJ_TYPE_SYMBOL:
		free(obj->str.ptr);
		break;

	}
	freeo(obj);

}

void retain(tfobj *o){
	o->refcount++;
}

void release(tfobj *o){
	assert(o->refcount > 0);
	o->refcount--;
	if (o->refcount == 0 ) freeObject(o)
}


/*====================================== List Object ======================================*/

tfobj *createListObject (void){
	tfobj *o = createObject(TFOBJ_TYPE_LIST);
	o -> list.elmnt = NULL;
	o-> list.len = 0;
	return o;
}
/*Add the new element at the end of the list 'list'
 *The caller chose to increment the refernce count of the added element if needed 
 *
 * */
void listPush(tfobj *l, tfobj *elemnt){
	l -> list.elmnt = xrealloc(l->list.elmnt,sizeof(tfobj*) * (l->list.len+1));
	l -> list.elmnt[l->list.len] = elemnt;
	l -> list.len++;

}

/* ========================= Turn program into Toy Fort list ============================= */
void parseSpaces(tfparser *parser){
	while(isspace(parser->p[0])){
		parser->p++; //We look our string and if we got a white space we go over 
	}
}

#define MAX_NUM_LEN 128
tfobj *parseNumber(tfparser *parser){
	char buf[128];
	char *start = parser->p;
	char *end ;
	if (parser->p[0]=='-') parser -> p++;
	while( parser->p[0] && isdigit(parser->p[0]) ) parser->p++;
	end = parser->p;
	int numlen = end - start ;

	if(numlen >= MAX_NUM_LEN) return NULL;

	memcpy(buf, start, numlen);
	//printf("%c\n", buf[0]);
	buf[numlen]=0;
	//printf("Inside parseNumber function printing the buffer: %s\n", buf);

	tfobj *o = createIntObject(atoi(buf));
	return o;


}

/*Return true (0) if the character 'c' is one of the list, false(1) otherwise*/

int is_symbol_char(int c){
	char symchars[] = "+-*/%" ;
	return isalpha(c) || strchr(symchars, c) != NULL ;
	return 0;

}

tfobj *parseSymbol(tfparser *parser){
	char *start = parser->p;
	while(parser->p[0] && is_symbol_char(parser->p[0])) parser -> p++ ;
	int len = parser->p - start;
	return createSymbolObject(start, len);
}

tfobj *compile(char *prg){
	tfparser parser;
	parser.prg = prg ;
	parser.p = prg ;

	tfobj *parsed = createListObject();

	while(parser.p){
		tfobj *o;
		char *token_start = parser.p; 
		parseSpaces(&parser);
		if (parser.p[0]==0) break ;//End of program reached
		if(isdigit(parser.p[0]) || 
				(parser.p[0]=='-' && isdigit(parser.p[1]))){
			o = parseNumber(&parser);	
		} else if(is_symbol_char(parser.p[0])){
			o = parseSymbol(&parser) ;
		}else {
			o = NULL;
		}

		// Check if the compilation produces parsing error
		if (o==NULL){
			release(parsed);
			printf("Syntax error near %32s ...\n", token_start);
			return NULL;
		} else {

			listPush(parsed, o);

		}
	}

	return parsed;
}


/*============================== Execution and Contex  =====================================*/

tfctx *createContext(void){
	tfctx *ctx = xmalloc(sizeof(*ctx)) ;
	ctx -> stack = createListObject() ;
	ctx -> functable.func_table = NULL;
	ctx -> functable.func_count = 0 ;
	registerFunction(ctx, "+", basicMathFunctions); //Those will be implemented later
	return ctx;
}



/*Trying to resolve and call functions associated to symbols
 *named 'word'. Return 0 if the symbol was actually bound to some function
 * and returns 0 otherwise.
 */
void callSymbol(tfctx *ctx, tfobj *word){

}

void exec( tfctx *ctx, tfobj *prg){

	assert(prg->type == TFOBJ_TYPE_LIST); //Executes the code only if the condition is respected
	for(size_t j=0; j < prg->list.len; j++){
		tfobj *word = prg->list.elmnt[j];
		switch(word->type){
			case TFOBJ_TYPE_SYMBOL:
				callSymbol(ctx, word) ;
				break;
			default:
				listPush(ctx->stack, word) ;
				retain(word);
				break;
		}
	}
}

/* ===================================== MAIN ============================================ */
int main(int argc, char **argv){

	//printf("%s %d\n", argv[0], argc) ;

	if(argc != 2){
		fprintf(stderr, "Usage %s <filename>\n", argv[0]) ; //We can capture the output of the error in this way
		return 1;
	}

	FILE *fp = fopen(argv[1], "r") ;
	if (fp==NULL){
		perror("Void opening Toy Forth program");
		return 1;
	}
	fseek(fp, 0, SEEK_END);
	long file_size = ftell(fp);
	char *prgrmtext = xmalloc(file_size+1) ;
	fseek(fp, 0, SEEK_SET);
	fread(prgrmtext, file_size, 1, fp) ;
	prgrmtext[file_size]=0 ;
	fclose(fp) ;


	tfobj *prg = compile(prgrmtext);

	printObject(prg);
	tfctx *ctx = createContext() ;
	exec(ctx, prg);

	printf("Stack context at end: ");
	printObject(ctx->stack) ;


	return 0;
	
}
