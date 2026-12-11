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

#suite Utility
#tcase test_available_moves
#test am_occupied_cell
	int *available_moves = get_available_moves(0, 0, y, x, table);
	ck_assert_ptr_null(available_moves);
#test am_true_positive
	int *available_moves = get_available_moves(0, 2, y, x, table);
	ck_assert_int_eq(available_moves[0], 0);
	ck_assert_int_eq(available_moves[1], 0);
	free(available_moves);
#test am_true_negative
	int *available_moves = get_available_moves(0, 2, y, x, table);
	ck_assert_int_ne(available_moves[2], 0);
	ck_assert_int_ne(available_moves[3], 0);
	ck_assert_int_ne(available_moves[4], 0);
	free(available_moves);

#tcase test_fill_impossible_moves
#test fim_true_positive
	table[0][4] = TABLE_EMPTY;
	table[1][0] = 5;
	table[1][1] = 13;
	fill_impossible_moves(0, y, x, table, &placed_symbols);
	ck_assert_int_eq(table[0][4], TABLE_X);
	ck_assert_int_eq(table[0][4], TABLE_X);
	table[1][0] = TABLE_EMPTY;
	table[1][1] = TABLE_EMPTY;
	table[1][4] = TABLE_EMPTY;
#test fim_false_positive
	table[0][4] = TABLE_EMPTY;
	table[1][0] = 5;
	table[1][1] = 13;
	fill_impossible_moves(0, y, x, table, &placed_symbols);
	ck_assert_int_eq(placed_symbols, 2);
    
#tcase test_get_row_col_cnt
#test grcc_allocated_memory
	int **row_col_cnt = get_row_col_cnt(y, x, table);
	ck_assert_ptr_nonnull(row_col_cnt);
	ck_assert_ptr_nonnull(NUM_ROW_CNT);
	ck_assert_ptr_nonnull(NUM_COL_CNT);
	ck_assert_ptr_nonnull(X_ROW_CNT);
	ck_assert_ptr_nonnull(X_COL_CNT);
	free(NUM_ROW_CNT);
	free(NUM_COL_CNT);
	free(X_ROW_CNT);
	free(X_COL_CNT);
	free(row_col_cnt);
#test grcc_correct_count
	int **row_col_cnt = get_row_col_cnt(y, x, table);
	ck_assert_int_eq(NUM_ROW_CNT[0], 3);
	ck_assert_int_eq(X_ROW_CNT[0], 1);
	ck_assert_int_eq(NUM_ROW_CNT[1], 1);
	ck_assert_int_eq(X_ROW_CNT[1], 0);
	ck_assert_int_eq(NUM_COL_CNT[4], 2);
	ck_assert_int_eq(X_COL_CNT[4], 1);
	ck_assert_int_eq(NUM_COL_CNT[3], 1);
	ck_assert_int_eq(X_COL_CNT[3], 0);
	free(NUM_ROW_CNT);
	free(NUM_COL_CNT);
	free(X_ROW_CNT);
	free(X_COL_CNT);
	free(row_col_cnt);
	
#main-pre
	create_board();
#main-post
	free_board();
