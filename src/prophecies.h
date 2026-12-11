#include <curses.h>

#define FIRST_COLOR 1 /**< ncurses color pair for the first player */
#define SECOND_COLOR 2 /**< ncurses color pair for the second player */
#define WHITE_COLOR 3
#define GREY_COLOR 4

#define WIN_CURSOR_X (cursor_x*5 + 1) /**< cursor x coordinate transformed into a window space, add 1 to get the pointed position instead */
#define WIN_CURSOR_Y (cursor_y*2) /**< cursor y coordinate transformed into a window space */

#define WIN_CURSOR_PTR_X ((*cursor_x)*5 + 1) /**< the same as @a WIN_CURSOS_X but for a pointer to cursor*/
#define WIN_CURSOR_PTR_Y ((*cursor_y)*2) /**< the same as @a WIN_CURSOS_Y but for a pointer to cursor*/

#define MAX ((x > y) ? x : y) /**< the highest grid dimention */

#define WIN_CURSOR ">" /**< symbol used to print a cursor */
#define WIN_X "X" /**< symbol used to print an  @a X */
#define TABLE_X 'x' /**< symbol used in  @a table for an  @a X */
#define TABLE_EMPTY '.'  /**< symbol used in  @a table for an empty space */

#define NUM_ROW_CNT row_col_cnt[0]
#define NUM_COL_CNT row_col_cnt[1]
#define X_ROW_CNT row_col_cnt[2]
#define X_COL_CNT row_col_cnt[3]
	
int arg_creeper = 0;
int arg_inverse = 0;
int arg_rm_highlight = 0;
int arg_ai = 0;

extern int* get_available_moves(int cursor_y, int cursor_x, int y, int x, char **table);
extern void print_available_moves(WINDOW *win, int cursor_y, int cursor_x, int y, int x, char **table);
extern void move_cursor(WINDOW *win, int *cursor_y, int *cursor_x, int distance_y, int distance_x);
extern void update_turn_order_caption(WINDOW *win, WINDOW *input, int turn_order, int cursor_y, int cursor_x);
extern void fill_impossible_moves(WINDOW *win, int y, int x, char **table, int *placed_symbols);
extern void place_x(WINDOW *win, int cursor_y, int cursor_x, char **table, int *placed_symbols);
extern void place_number(WINDOW *win, char number, int turn_cnt, int cursor_y, int cursor_x, char **table, int *placed_symbols);
extern int** get_row_col_cnt(int y, int x, char **table);
extern int ai_evaluate_turn(char number, int cursor_y, int cursor_x, int y, int x, char **table, int **row_col_cnt);
extern int ai_make_best_turn(WINDOW *win, int *cursor_y, int *cursor_x, int y, int x, char **table, int *placed_symbols);
