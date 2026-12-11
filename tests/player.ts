#include <check.h>
#include <stdlib.h>
#include "prophecies.h"

/* Most tests use the same board, that is:
 * 5  4  . *3  x
 * .  .  4  .  .
 **3  .  x  . *2
 * 4  .  .  .  1
 */

int y = 4;
int x = 5;
int placed_symbols = 0;
char **table;

void create_board() {
	table = malloc(y * sizeof(char*));
	for(int i = 0; i < y; i++)
		table[i] = malloc(x * sizeof(char));
	for(int i = 0; i < y; i++)
		for(int j = 0; j < x; j++)
			table[i][j] = TABLE_EMPTY;
	table[0][0] = 5;
	table[0][1] = 4;
	table[0][3] = 13;
	table[0][4] = TABLE_X;
	table[1][2] = 4;
	table[2][0] = 13;
	table[2][2] = TABLE_X;
	table[2][4] = 12;
	table[3][0] = 4;
	table[3][4] = 1;
}

void free_board() {
	for(int i = 0; i < y; i++)
		free(table[i]);
	free(table);
}
    
#suite Player
#tcase test_place_x
/*#test px_occupied_cell
	place_x(0, 0, 1, table, &placed_symbols);
	ck_assert_int_ne(table[0][1], TABLE_X);
	ck_assert_int_eq(placed_symbols, 0);*/
#test px_correct_placement
	place_x(0, 0, 2, table, &placed_symbols);
	ck_assert_int_eq(table[0][2], TABLE_X);
#test px_correct_counter
	place_x(0, 0, 2, table, &placed_symbols);
	ck_assert_int_eq(placed_symbols, 1);
    
#tcase test_place_number
/*#test pn_occupied_cell
	place_number(0, 1, 0, 0, 4, table, &placed_symbols);
	ck_assert_int_eq(table[0][4], TABLE_X);*/
#test pn_first_player
	place_number(0, 1, 0, 1, 0, table, &placed_symbols);
	ck_assert_int_eq(table[1][0], 1);
	ck_assert_int_eq(placed_symbols, 1);
#test pn_second_player
	place_number(0, 1, 1, 1, 0, table, &placed_symbols);
	ck_assert_int_eq(table[1][0], 11);
	ck_assert_int_eq(placed_symbols, 1);
	
#main-pre
	create_board();
#main-post
	free_board();
