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
    
#suite AI
#tcase test_evaluate_turn
#test et_dumb_turn_better
	table[1][0] = TABLE_X;
	table[1][1] = TABLE_X;
	int **row_col_cnt = get_row_col_cnt(y, x, table);
	ck_assert_int_gt(ai_evaluate_turn(3, 1, 4, y, x, table, row_col_cnt), ai_evaluate_turn(TABLE_X, 1, 4, y, x, table, row_col_cnt));
	free(NUM_ROW_CNT);
	free(NUM_COL_CNT);
	free(X_ROW_CNT);
	free(X_COL_CNT);
	free(row_col_cnt);

#tcase test_inverse_evaluate_turn
#test iet_dumb_turn_better
	arg_inverse = 1;
	table[1][1] = 1;
	int **row_col_cnt = get_row_col_cnt(y, x, table);
	ck_assert_int_gt(ai_evaluate_turn(TABLE_X, 1, 4, y, x, table, row_col_cnt), ai_evaluate_turn(3, 1, 4, y, x, table, row_col_cnt));
	free(NUM_ROW_CNT);
	free(NUM_COL_CNT);
	free(X_ROW_CNT);
	free(X_COL_CNT);
	free(row_col_cnt);

#tcase test_best_turn
#test bt_dumb_turn_better
	/* 
 * 2  .
 * .  .
 */
	free_board();
	y = 2;
	x = 2;
	table = malloc(y * sizeof(char*));
	for(int i = 0; i < y; i++)
		table[i] = malloc(x * sizeof(char));
	for(int i = 0; i < y; i++)
		for(int j = 0; j < x; j++)
			table[i][j] = TABLE_EMPTY;
	table[0][0] = 2;
	ai_make_best_turn(0, 0, 0, y, x, table, &placed_symbols);
	ck_assert_int_eq(table[1][1], 12);
#test bt_correct_counter
	ai_make_best_turn(0, 0, 0, y, x, table, &placed_symbols);
	ck_assert_int_eq(placed_symbols, 1);
	
#main-pre
	create_board();
#main-post
	free_board();
