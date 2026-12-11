/** @mainpage Game of Prophecies library
 * @copydetails library
 */
/** @page library Game of Prophecies library
 * This is the game for two players 'Prophecies' designed by Andy Juell
 * 
 * @section HOW_TO_PLAY
 * Take turns marking empty cells with either a number or an 'X'.
 * 
 * Each number is a kind of prophecy: a prediction of how many numbers will eventually 
 * appear in that row or column.
 * 
 * The smallest usable number is 1, and the largest is the length of the row or column (whichever is larger).
 * 
 * An 'X' simply fills up a spot, ensuring no number appears there.
 * 
 * No number can appear twice in a given row or column.
 * 
 * If a cell becomes impossible to fill, it is automatically marked with an 'X'.
 * 
 * Play until the board is full.
 * 
 * Whoever made the correct prophecy is awarded amount of points equal to a prophecy number.
 * 
 * Whoever scores more points is the winner. A tie counts as a second‐player win.
 * 
 * @section HOW_TO_USE
 * Start by running: prophecies [ @a size <2-9> <2-9> ] [ @a options ]
 * 
 * Use arrow keys or 'wasd' to move cursor.
 * 
 * @section OPTIONS
 * - *--size* <2-9> <2-9> -- amount of rows and columns (6 X 6 by default)
 * - *--ai* -- play against AI
 * - *--inverse* -- special game mode where you need to predict an amount of X's instead of numbers
 * - *--creeper* -- replaces playing board with a creeper head
 * - *--rm-highlight* -- removes highlight of correct prophecies at the end of the game
 *
 * @section AUTHORS
 * 
 * - Original designer [Andy Juell]
 * - Programming [Arcane Pact](https://github.com/ArcanePact/Prophecies/tree/master)
 */
#include <stdlib.h>
#include <curses.h>
#include <libintl.h>
#include "prophecies.h"

/** Calculates if every number available to place in a given cell ( @p cursor_y,  @p cursor_x).
 *
 * @param cursor_y,cursor_x cell coordinates
 * @param y,x size of the playing board
 * @param table array with a playing board
 * @return allocated array of @a MAX values, element  @a i is equal to zero if the move @a  i+1 is available
 *
 * - If the cell is already occupied returns 0.
 */
int* get_available_moves(int cursor_y, int cursor_x, int y, int x, char **table) {
	if(table[cursor_y][cursor_x] != '.')
		return 0;
	
	int *num_cnt = malloc(MAX * sizeof(int));
	for(int i = 0; i < MAX; i++) {
		num_cnt[i] = 0;
	}
		
	for(int i = 0; i < y; i++)
		if(table[i][cursor_x] != 'x' && table[i][cursor_x] != '.')
			num_cnt[table[i][cursor_x] % 10 - 1] += 1;
				
	for(int i = 0; i < x; i++)
		if(table[cursor_y][i] != 'x' && table[cursor_y][i] != '.')
			num_cnt[table[cursor_y][i] % 10 - 1] += 1;
		
	return num_cnt;
}

/** Prints  @a X and available number moves for a given cell ( @p cursor_y,  @p cursor_x) in a window  @p win.
 *
 * @param win ncurses window with a playing board
 * @param cursor_y,cursor_x cell coordinates
 * @param y,x size of the playing board
 * @param table array with a playing board
 *
 */
void print_available_moves(WINDOW *win, int cursor_y, int cursor_x, int y, int x, char **table) {
	mvwprintw(win, 1, 0, "                         ");
	if(table[cursor_y][cursor_x] != TABLE_EMPTY)
		return;
	mvwprintw(win, 1, 0, WIN_X);
	
	int *num_cnt = get_available_moves(cursor_y, cursor_x, y, x, table);
		
	for(int i = 0; i < MAX; i++)
		if(num_cnt[i] == 0)
			mvwprintw(win, 1, i*2 + 1, " %d", i + 1);
			
	free(num_cnt);
}

/** Moves a cursor from ( @p cursor_y,  @p cursor_x) to ( @p cursor_y  + @p distance_y,  @p cursor_x  + @p distance_x).
 *
 * @param win ncurses window with a playing board
 * @param cursor_y,cursor_x coordinates of the cell the cursor is pointing to
 * @param distance_y,distance_x relative distance of the cell cursor will be moved to
 *
 * - Doesn't guarantee that the cursor will remain inside of the board
 * - @p cursor_y and  @p cursor_x will be changed
 */
void move_cursor(WINDOW *win, int *cursor_y, int *cursor_x, int distance_y, int distance_x) {
	mvwprintw(win, WIN_CURSOR_PTR_Y, WIN_CURSOR_PTR_X, " ");
	(*cursor_y) += distance_y;
	(*cursor_x) += distance_x;
	mvwprintw(win, WIN_CURSOR_PTR_Y, WIN_CURSOR_PTR_X, WIN_CURSOR);
	wrefresh(win);
}

/** Prints a caption with a turn order in the @p  input_win.
 *
 * @param board_win ncurses window with a playing board
 * @param input_win ncurses window with a caption
 * @param turn_cnt even for the first player, odd for the second
 * @param cursor_y,cursor_x coordinates of the cell the cursor is pointing to
 *
 * - Doesn't guarantee that the cursor will remain inside of the board
 * - Color pair of  @p board_win and  @p input_win will be changed
 */
void update_turn_order_caption(WINDOW *board_win, WINDOW *input_win, int turn_cnt, int cursor_y, int cursor_x) {
	wclear(input_win);
	if(turn_cnt % 2 == 0) {
		wattron(input_win, COLOR_PAIR(FIRST_COLOR));
		wattron(board_win, COLOR_PAIR(FIRST_COLOR));
		if(arg_ai == 0)
			wprintw(input_win, gettext("First player's turn."));
	} else {
		wattron(input_win, COLOR_PAIR(SECOND_COLOR));
		wattron(board_win, COLOR_PAIR(SECOND_COLOR));
		if(arg_ai == 0)
			wprintw(input_win, gettext("Second player's turn."));
	}
	mvwprintw(board_win, WIN_CURSOR_Y, WIN_CURSOR_X, WIN_CURSOR);
	wrefresh(board_win);
}

/** Places an  @a X in each cell where no moves ara available.
 *
 * @param win ncurses window with a playing board
 * @param y,x size of the playing board
 * @param table array with a playing board
 * @param placed_symbols counter of occupied cells
 *
 * - @p table and  @p placed_symbols will be changed
 */
void fill_impossible_moves(WINDOW *win, int y, int x, char **table, int *placed_symbols){
	int *available_moves;
	for(int i = 0; i < y; i++) {
		for(int j = 0; j < x; j++) {
			available_moves = get_available_moves(i, j, y, x, table);
			if(available_moves != 0) {
				char move_available = 0;
				for(int k = 0; k < MAX; k++)
					if(available_moves[k] == 0)
						move_available = 1;
				if(move_available == 0){
					place_x(win, i, j, table, placed_symbols);
				}
				free(available_moves);
			}
		}
	}
}

/** Places an @a  X in a given cell ( @p cursor_y,  @p cursor_x).
 *
 * @param win ncurses window with a playing board
 * @param cursor_y,cursor_x cell coordinates
 * @param table array with a playing board
 * @param placed_symbols counter of occupied cells
 *
 * - @p table and  @p placed_symbols will be changed
 * - doesn't check if the cell is occupied (used for a recolloring when the game is over)
 */
void place_x(WINDOW *win, int cursor_y, int cursor_x, char **table, int *placed_symbols){
	table[cursor_y][cursor_x] = TABLE_X;
	if(win != 0)
		mvwprintw(win, WIN_CURSOR_Y, WIN_CURSOR_X + 1, WIN_X);
	(*placed_symbols)++;
	if(win != 0)
		wrefresh(win);
}

/** Places a number  @p number in a given cell ( @p cursor_y,  @p cursor_x).
 *
 * @param win ncurses window with a playing board
 * @param number a value of the number, not the symbol
 * @param turn_cnt even for the first player, odd for the second
 * @param cursor_y,cursor_x cell coordinates
 * @param table array with a playing board
 * @param placed_symbols counter of occupied cells
 *
 * - @p number is not guarantee to be from 1 to 9, but it should be
 * - if the  @p number was placed by the first player, the table will have its value on its place
 * - if the  @p number was placed by the second player, the table will have  @p number + 10 on its place
 * - @p table and  @p placed_symbols will be changed
 * - doesn't check if the cell is occupied (used for a recolloring when the game is over)
 * - does not check if a turn is available by  @a get_available_moves
 */
void place_number(WINDOW *win, char number, int turn_cnt, int cursor_y, int cursor_x, char **table, int *placed_symbols){
	table[cursor_y][cursor_x] = number + 10 * (turn_cnt % 2);
	if(win != 0)
		mvwprintw(win, WIN_CURSOR_Y, WIN_CURSOR_X + 1, "%d", number);
	(*placed_symbols)++;
	if(win != 0)
		wrefresh(win);
}

/** Counts amount of numbers and  @a X's for each row and coloumn.
 *
 * @param y,x size of the playing board
 * @param table array with a playing board
 * 
 * @return allocated array, use  @a NUM_ROW_CNT[i],  @a X_ROW_CNT[i] for rows
 * and  @a NUM_COL_CNT[j],  @a X_COL_CNT[i] for columns
 *
 */
int **get_row_col_cnt(int y, int x, char **table) {
	int **row_col_cnt = malloc(4 * sizeof(int*));
	NUM_ROW_CNT = malloc(y * sizeof(int));
	X_ROW_CNT = malloc(y * sizeof(int));
	NUM_COL_CNT = malloc(x * sizeof(int));
	X_COL_CNT = malloc(x * sizeof(int));
	for(int i = 0; i < y; i++) {
		NUM_ROW_CNT[i] = 0;
		X_ROW_CNT[i] = 0;
	}
	for(int i = 0; i < x; i++) {
		NUM_COL_CNT[i] = 0;
		X_COL_CNT[i] = 0;
	}
	for(int i = 0; i < y; i++)
		for(int j = 0; j < x; j++) {
			if(table[i][j] < 20) {
				NUM_ROW_CNT[i]++;
				NUM_COL_CNT[j]++;
			} else if(table[i][j] == TABLE_X) {
				X_ROW_CNT[i]++;
				X_COL_CNT[j]++;
			}
	}
	return row_col_cnt;
}

/** Evaluates how good is a turn  @p number into a given cell ( @p cursor_y,  @p cursor_x).
 *
 * @param number turn value, integer from 1 to 9 or  @a TABLE_X
 * @param cursor_y,cursor_x cell coordinates
 * @param y,x size of the playing board
 * @param table array with a playing board
 * @param row_col_cnt array recieved by  @a get_row_col_cnt()
 * 
 * @return score counted by the following rules
 * 
 * - if move will ruin opponents premonition, adds its amount to the score
 * - if move will ruin yours premonition, subtracts its amount from the score
 * - if move will make yours premonition absolute, adds five times its amount to the score
 * - if move will make opponents premonition absolute, adds five times its amount to the score
 * - if move is a possible but not absolute premonition, adds its value to the score
 */
int ai_evaluate_turn(char number, int cursor_y, int cursor_x, int y, int x, char **table, int **row_col_cnt) {
	const int ABSOLUTE_MUL = 5; 
	int score = 0;
	if(table[cursor_y][cursor_x] != TABLE_EMPTY)
		return score;
	
	for(int i = 0; i < y; i++) {
		if (arg_inverse == 0){
			//opponents premonition is ruined 
			if(table[i][cursor_x] < 10 && (number < 10 && NUM_COL_CNT[cursor_x] == table[i][cursor_x]
				|| number == TABLE_X && X_COL_CNT[cursor_x] == y - table[i][cursor_x])) {
					score += table[i][cursor_x];
			//yours premonition is ruined
			} else if(table[i][cursor_x] < 20 && (number < 10 && NUM_COL_CNT[cursor_x] == table[i][cursor_x] % 10
				|| number == TABLE_X && X_COL_CNT[cursor_x] == y - table[i][cursor_x] % 10)) {
					score -= table[i][cursor_x] % 10;
			//oponentss premonition became absolute
			} else if(table[i][cursor_x] < 10 && NUM_COL_CNT[cursor_x] + X_COL_CNT[cursor_x] == y-1 && (
				number < 10 && NUM_COL_CNT[cursor_x] + 1 == table[i][cursor_x]
				|| number == TABLE_X && NUM_COL_CNT[cursor_x] == table[i][cursor_x])) {
					score -= ABSOLUTE_MUL * table[i][cursor_x];
			//yours premonition became absolute
			} else if(table[i][cursor_x] < 20 && NUM_COL_CNT[cursor_x] + X_COL_CNT[cursor_x] == y-1 && (
				number < 10 && NUM_COL_CNT[cursor_x] + 1 == table[i][cursor_x] % 10
				|| number == TABLE_X && NUM_COL_CNT[cursor_x] == table[i][cursor_x] % 10)) {
					score += ABSOLUTE_MUL * table[i][cursor_x] % 10;
			}
		} else {
			//opponents premonition is ruined 
			if(table[i][cursor_x] < 10 && (number == TABLE_X && X_COL_CNT[cursor_x] == table[i][cursor_x]
				|| number < 10 && NUM_COL_CNT[cursor_x] == y - table[i][cursor_x])) {
					score += table[i][cursor_x];
			//yours premonition is ruined
			} else if(table[i][cursor_x] < 20 && (number == TABLE_X && X_COL_CNT[cursor_x] == table[i][cursor_x] % 10
				|| number < 10 && NUM_COL_CNT[cursor_x] == y - table[i][cursor_x] % 10)) {
					score -= table[i][cursor_x] % 10;
			//oponentss premonition became absolute
			} else if(table[i][cursor_x] < 10 && NUM_COL_CNT[cursor_x] + X_COL_CNT[cursor_x] == y-1 && (
				number == TABLE_X && X_COL_CNT[cursor_x] + 1 == table[i][cursor_x]
				|| number < 10 && X_COL_CNT[cursor_x] == table[i][cursor_x])) {
					score -= ABSOLUTE_MUL * table[i][cursor_x];
			//yours premonition became absolute
			} else if(table[i][cursor_x] < 20 && NUM_COL_CNT[cursor_x] + X_COL_CNT[cursor_x] == y-1 && (
				number == TABLE_X && X_COL_CNT[cursor_x] + 1 == table[i][cursor_x] % 10
				|| number < 10 && X_COL_CNT[cursor_x] == table[i][cursor_x] % 10)) {
					score += ABSOLUTE_MUL * table[i][cursor_x] % 10;
			}
		}
	}
	
	for(int i = 0; i < x; i++) {
		if (arg_inverse == 0){
			//opponents premonition is ruined 
			if(table[cursor_y][i] < 10 && (number < 10 && NUM_ROW_CNT[cursor_y] == table[cursor_y][i]
				|| number == TABLE_X && X_ROW_CNT[cursor_y] == x - table[cursor_y][i])) {
					score += table[cursor_y][i];
			//yours premonition is ruined
			} else if(table[cursor_y][i] < 20 && (number < 10 && NUM_ROW_CNT[cursor_y] == table[cursor_y][i] % 10
				|| number == TABLE_X && X_ROW_CNT[cursor_y] == x - table[cursor_y][i] % 10)) {
				score -= table[cursor_y][i] % 10;
			//oponentss premonition became absolute
			} else if(table[cursor_y][i] < 10 && NUM_ROW_CNT[cursor_y] + X_ROW_CNT[cursor_y] == x-1 && (
				number < 10 && NUM_ROW_CNT[cursor_y] + 1 == table[cursor_y][i]
				|| number == TABLE_X && NUM_ROW_CNT[cursor_y] == table[cursor_y][i])) {
					score -= ABSOLUTE_MUL * table[cursor_y][i];
			//yours premonition became absolute
			} else if(table[cursor_y][i] < 20 && NUM_ROW_CNT[cursor_y] + X_ROW_CNT[cursor_y] == x-1 && (
				number < 10 && NUM_ROW_CNT[cursor_y] + 1 == table[cursor_y][i] % 10
				|| number == TABLE_X && NUM_ROW_CNT[cursor_y] == table[cursor_y][i] % 10)) {
					score += ABSOLUTE_MUL * table[cursor_y][i] % 10;
			}
		} else {
			//opponents premonition is ruined 
			if(table[cursor_y][i] < 10 && (number == TABLE_X && X_ROW_CNT[cursor_y] == table[cursor_y][i]
				|| number < 10 && NUM_ROW_CNT[cursor_y] == x - table[cursor_y][i])) {
					score += table[cursor_y][i];
			//yours premonition is ruined
			} else if(table[cursor_y][i] < 20 && (number == TABLE_X && X_ROW_CNT[cursor_y] == table[cursor_y][i] % 10
				|| number < 10 && NUM_ROW_CNT[cursor_y] == x - table[cursor_y][i] % 10)) {
					score -= table[cursor_y][i] % 10;
			//oponentss premonition became absolute
			} else if(table[cursor_y][i] < 10 && NUM_ROW_CNT[cursor_y] + X_ROW_CNT[cursor_y] == x-1 && (
				number == TABLE_X && X_ROW_CNT[cursor_y] + 1 == table[cursor_y][i]
				|| number < 10 && X_ROW_CNT[cursor_y] == table[cursor_y][i])) {
					score -= ABSOLUTE_MUL * table[cursor_y][i];
			//yours premonition became absolute
			} else if(table[cursor_y][i] < 20 && NUM_ROW_CNT[cursor_y] + X_ROW_CNT[cursor_y] == x-1 && (
				number == TABLE_X && X_ROW_CNT[cursor_y] + 1 == table[cursor_y][i] % 10
				|| number < 10 && X_ROW_CNT[cursor_y] == table[cursor_y][i] % 10)) {
					score += ABSOLUTE_MUL * table[cursor_y][i] % 10;
			}
		}
	}
	
	//if itself is absolute premonition
	if(number < 10 && NUM_ROW_CNT[cursor_y] + X_ROW_CNT[cursor_y] == y-1 && (
		arg_inverse == 0 && NUM_ROW_CNT[cursor_y] + 1 == number
		|| arg_inverse == 1 && X_ROW_CNT[cursor_y] == number))
			score += ABSOLUTE_MUL * number;
	//if itself is possible premonition
	else if(number < 10  && (
		arg_inverse == 0 && NUM_ROW_CNT[cursor_y] + 1 <= number && X_ROW_CNT[cursor_y] <= x-number
		|| arg_inverse == 1 && X_ROW_CNT[cursor_y] <= number && NUM_ROW_CNT[cursor_y] <= x-number-1))
			score += number;
			
	//if itself is absolute premonition
	if(number < 10 && NUM_COL_CNT[cursor_x] + X_COL_CNT[cursor_x] == x-1 && (
		arg_inverse == 0 && NUM_COL_CNT[cursor_x] + 1 == number
		|| arg_inverse == 1 && X_COL_CNT[cursor_x] == number))
			score += ABSOLUTE_MUL * number;
	//if itself is possible premonition
	else if(number < 10  && (
		arg_inverse == 0 && NUM_COL_CNT[cursor_x] + 1 <= number && X_COL_CNT[cursor_x] <= y-number
		|| arg_inverse == 1 && X_COL_CNT[cursor_x] <= number && NUM_COL_CNT[cursor_x] <= y-number-1))
			score += number;
	
	return score;
}

/** Makes a turn for the AI.
 *
 * @param win ncurses window with a playing board
 * @param cursor_y,cursor_x position of the cursor, used for visuals
 * @param y,x size of the playing board
 * @param table array with a playing board
 * @param row_col_cnt array recieved by  @a get_row_col_cnt()
 * @param placed_symbols counter of occupied cells
 * 
 * @return best turn's score
 * 
 * - AI is considered the second player
 * - @p table and  @p placed_symbols will be changed
 * - @p cursor_y and  @p cursor_x will be changed
 * - changes  @p win colour to white, if  @a X is placed
 */
int ai_make_best_turn(WINDOW *win, int *cursor_y, int *cursor_x, int y, int x, char **table, int *placed_symbols) {
	int **row_col_cnt = get_row_col_cnt(y, x, table);
	
	int best_score = -100000;
	char best_number = TABLE_EMPTY;
	int best_y = 0;
	int best_x = 0;
	
	int* available_moves;
	int score = 0;
	
	for(int i = 0; i < y; i++)
		for(int j = 0; j < x; j++) {
			if(table[i][j] != TABLE_EMPTY)
				continue;
			available_moves = get_available_moves(i, j, y, x, table);
			for(char k = 0; k < MAX; k++) {
				if (available_moves[k] == 0)
					score = ai_evaluate_turn(k + 1, i, j, y, x, table, row_col_cnt);
				if (score > best_score) {
					best_score = score;
					best_number = k + 1;
					best_y = i;
					best_x = j;
				}
			}
			score = ai_evaluate_turn(TABLE_X, i, j, y, x, table, row_col_cnt);
			if (score > best_score) {
				best_score = score;
				best_number = TABLE_X;
				best_y = i;
				best_x = j;
			}
			free(available_moves);
		}
	
	if(best_number == TABLE_X) {
		wattron(win, COLOR_PAIR(WHITE_COLOR));
		place_x(win, best_y, best_x, table, placed_symbols);
	}
	else if(best_number != TABLE_EMPTY)
		place_number(win, best_number, 1, best_y, best_x, table, placed_symbols);
	
	if(win != 0)
		move_cursor(win, cursor_y, cursor_x, best_y - *cursor_y, best_x - *cursor_x);
	
	free(NUM_ROW_CNT);
	free(NUM_COL_CNT);
	free(X_ROW_CNT);
	free(X_COL_CNT);
	free(row_col_cnt);
	
	return best_score;
}
