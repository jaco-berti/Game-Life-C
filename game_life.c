#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>

#define COLS 30
#define ROWS 30
#define GRID_CELLS (COLS*ROWS)
#define ALIVE '*'
#define DEAD '.'
#define MAX_COLS_SPACES 5
#define MAX_ROWS_SPACES 5
#define USLEEPTIME 50000

int cell_to_index(int x, int y) {
	if(x < 0) {
		x = (-x) % COLS;
		x = COLS - x;
	}
	if(y < 0) {
		y = (-y) % ROWS;
		y = ROWS - y;
	}

	if(x >= COLS) x = x % COLS;
	if(y >= ROWS) y = y % ROWS;

	return y*COLS+x;
}

void setcell(char* grid, int x, int y, char state) {
	grid[cell_to_index(x,y)] = state;
}

char getcell(char *grid, int x, int y) {
	return grid[cell_to_index(x,y)];
}

void print_grid(char *grid, int spaces_cols_num, int spaces_rows_num) {
	system("cls");
	char spaces_cols[MAX_COLS_SPACES];
	char spaces_rows[MAX_ROWS_SPACES];

	if(spaces_cols_num > 0 && spaces_cols_num <= MAX_COLS_SPACES) {
		for(int i = 0; i < spaces_cols_num; i++) {
			spaces_cols[i] = ' ';
		}
	}

	if(spaces_rows_num > 0 && spaces_rows_num <= MAX_ROWS_SPACES) {
		for(int i = 0; i < spaces_rows_num; i++) {
			spaces_rows[i] = '\n';
		}
	}

	for(int y = 0; y < ROWS; y++) {
		for(int x = 0; x < COLS; x++) {
			printf("%c%s", getcell(grid,x,y), spaces_cols);
		}
		if(spaces_rows_num == 0) printf("\n");
		else printf("\n%s", spaces_rows);
	}
}

void set_grid(char *grid, char state) {
	for(int y = 0; y < ROWS; y++) {
		for(int x = 0; x < COLS; x++) {
			setcell(grid,x,y,state);
		}
	}
}

int count_living_neighbors(char *grid, int x, int y) {
	int alive = 0;
	for(int yo = -1; yo <= 1; yo++) {
		for(int xo = -1; xo <= 1; xo++) {
			if(xo == 0 && yo == 0) continue;
			if(getcell(grid,x+xo,y+yo) == ALIVE) alive++;
		}
	}

	return alive;
}

void compute_new_state(char *old_grid, char *new_grid) {
	for(int y = 0; y < ROWS; y++) {
		for(int x = 0; x < COLS; x++) {
			int num_alive = count_living_neighbors(old_grid,x,y);
			int new_state = DEAD;
			if(getcell(old_grid,x,y) == ALIVE) {
				if(num_alive == 2 || num_alive == 3)
					new_state = ALIVE;
			} else {
				if(num_alive == 3) new_state = ALIVE;
			}
			setcell(new_grid,x,y,new_state);
		}
	}
}

int main(void) {
	char old_grid[GRID_CELLS];
	char new_grid[GRID_CELLS];
	set_grid(old_grid, DEAD);
	setcell(old_grid,10,10,ALIVE);
	setcell(old_grid,10,9,ALIVE);
	setcell(old_grid,9,10,ALIVE);
	setcell(old_grid,10,11,ALIVE);
	setcell(old_grid,11,11,ALIVE);

	while(1) {
		compute_new_state(old_grid, new_grid);
		print_grid(new_grid, 2, 0);
		usleep(USLEEPTIME);
		compute_new_state(new_grid, old_grid);
		print_grid(old_grid, 2, 0);
		usleep(USLEEPTIME);
	}

	return 0;
}