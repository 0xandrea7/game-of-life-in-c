#include <unistd.h>
#include <string.h>
#include <stdlib.h>
#include <stdio.h>

#define COLS 20
#define LINES 20
#define TOTAL 400 
#define DEAD '.'
#define ALIVE '*'

//struct that contains the table
struct Game{
	char table[TOTAL];
	char new_table[TOTAL];
};

void init_game(struct Game *game){
	memset(game->table, DEAD, TOTAL);
	memset(game->new_table, DEAD, TOTAL);
}

//printing the table and cleaning the screen
void print(struct Game *game){
	printf("\033[H\033[J");
	for (int i = 0; i < TOTAL; i++){
		printf("%c", game->table[i]);
		if ((i + 1) % COLS == 0) {
			printf("\n");
		}
	}
	printf("\n");
}

// edit the value of a cell x
void insert_cell(struct Game *game, int x){
	game->table[x] = ALIVE;
}

/* Checking for the neighbours of cell x and change its value 
*/

void check_cells(struct Game *game,int x){
	int counter = 0;
    int cx = x % COLS; // Colonna attuale
    int cy = x / COLS; // Riga attuale
    for (int dy = -1; dy <= 1; dy++) {
        for (int dx = -1; dx <= 1; dx++) {
            if (dx == 0 && dy == 0) continue;
            int nx = (cx + dx + COLS) % COLS;
            int ny = (cy + dy + LINES) % LINES;

            int neighbor_idx = ny * COLS + nx;

            if (game->table[neighbor_idx] == ALIVE) {
                counter++;
            }
        }
    }
	if (game->table[x] == ALIVE && 
			(counter == 2 || counter == 3)){
		game->new_table[x] = ALIVE;
	}else if(game->table[x] == DEAD && counter == 3){
		game->new_table[x] = ALIVE;
	}else{
		game->new_table[x] = DEAD;
	}
}

//changing status of the cells in the table
void changing(struct Game *game){
	for (int i = 0; i < TOTAL; i++){
		check_cells(game, i); 
	}
	memcpy(game->table, game->new_table, TOTAL);
}

int main(void){
	struct Game game;
	//initialize the table to all dead cells
	init_game(&game);

	/*
	   change if you want to edit 
	   the first position on the table
	*/

	insert_cell(&game,188);
    insert_cell(&game,190);
    insert_cell(&game,209);
    insert_cell(&game,210);
    insert_cell(&game,229);

	print(&game);

	//starting infinite loop
	while(1){

		changing(&game);
		print(&game);
		usleep(100000);
	}

	return 0;
}
