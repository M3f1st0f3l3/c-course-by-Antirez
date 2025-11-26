#include <stdio.h>
#include <unistd.h>

#define GRID_ROWS 20 
#define GRID_COLS 20 
#define GRID_SIZE (GRID_ROWS*GRID_COLS) 
#define ALIVE '*'
#define DEAD '.' 

/*I need a function which transforms x and y coordinates in a position
 * on my grid. This function ensures to not have the problem of going
 * out of index.  */

int cell_to_index( int x, int y){

	if(x < 0){
		x = (-x) % GRID_COLS ; 
		x =  GRID_COLS - x ;
	}
	if(y<0){
		y = (-y) % GRID_ROWS ; 
		y =  GRID_ROWS - y ;

	}
	if (x >= GRID_COLS) x = x % GRID_COLS ;
	if (y >= GRID_ROWS) y = y % GRID_ROWS ;

	return y*GRID_ROWS + x;
}

/* This function sets the specified cell at x,y to the specified state */
void set_cell (char *grid, int x, int y, char state){
	grid[cell_to_index(x, y)] = state ;
}

/* The function return the state of the grid at x,y */
char get_cell(char *grid, int x, int y){ 
	return 	grid[cell_to_index(x, y)] ;
}

/*This function will print the grid on the screen, clearing the terminal using the 
 * required VT100 escape sequence */

void print_grid(char *grid){

	printf("\x1b[3j\x1b[H\x1b[2J");
	printf("  ");
	for( int y = 0; y < GRID_ROWS ; y++){
		if ( y < 10 ) printf("  %d ",  y);
		if ( y >= 10 ) printf(" %d ",  y);

	}
	printf("\n");

	for(int y=0; y < GRID_ROWS; y++){
		for(int x=0; x< GRID_COLS; x++){
			if(x == 0 && y < 10 ) printf( "%d  ", y) ; 
			if(x == 0 && y >= 10 ) printf( "%d ", y) ; 

			printf( " %c  ", get_cell(grid, x, y)) ;
		}
		
		printf("\n") ;
	}
}

/*Sets all the grid's cells to the initial state */
void set_grid(char *grid, char state ){
	for(int y=0; y < GRID_ROWS; y++){
		for(int x=0; x< GRID_COLS; x++){
			set_cell(grid, x, y, state)  ;
		}
	}

}

/*This function returns the number of alives cells around the cell in
 * the position x,y (max 8cell)*/
int count_living_neighbours ( char *grid, int x, int y){
	int alive = 0;
	for( int yo = -1 ; yo <= 1; yo++ ){
		for( int xo = -1 ; xo <= 1; xo++ ){
			if(xo == 0 && yo== 0) {
				continue ;
			}
			if(get_cell(grid, x+xo, y+yo)==ALIVE) {
				alive++;
			}
		}
	}
	return alive ;
}

/*Compute the new states of the game of life according to its rule*/
void compute_new_state(char *old, char *new){
	for(int y=0; y < GRID_ROWS; y++){
		for(int x=0; x< GRID_COLS; x++){
			int n_alive = count_living_neighbours(old, x, y) ;
			char new_state = DEAD ;
			if(get_cell(old, x, y) == ALIVE){
				if(n_alive == 2 || n_alive == 3){
					new_state = ALIVE ;
				} 			
			} else { 
				if( n_alive == 3){
					new_state = ALIVE ;
				}
			
			}
			set_cell(new, x, y, new_state) ;
		}
	}
}

int main(void){ 

	char Old_Grid[GRID_SIZE];
	char New_Grid[GRID_SIZE];
	set_grid(Old_Grid, DEAD);
	set_cell(Old_Grid, 10, 10, ALIVE) ;
	set_cell(Old_Grid, 9, 10, ALIVE) ;
	set_cell(Old_Grid, 11, 10, ALIVE) ;
	set_cell(Old_Grid, 11, 9, ALIVE) ;
	set_cell(Old_Grid, 10, 8, ALIVE) ;

	/*
	 * Osserviamo le migliorie possibili di questo codice 
	 * usando i puntatori
	 */

	char *old = Old_Grid ;
	char *new = New_Grid ;
	while(1){
		compute_new_state(old, new);
		print_grid(New_Grid);
		usleep(100000);

		//Possiamo introdurre un terzo pointer per eseguire un pointer swap
		
		char *tmp = old;
		old = new;
		new = tmp;
	/*	compute_new_state(New_Grid, Old_Grid); Con i puntatori si può fare di meglio
		print_grid(Old_Grid);
		usleep(100000);
	*/
	}



	return 0;
}
