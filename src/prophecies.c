#include <curses.h>
#include <locale.h>
#include <string.h>
#include <stdlib.h>
#include <libintl.h>
#include <locale.h>
#include "prophecies.h"

/** @page prophecies
 * A game of premonition for two players
 * @section SYNOPSIS
 * `prophecies` \a size <2-9> <2-9> [ \a options ]
 * @section DESCRIPTION
 * Runs a game on a grid specified with \a size.
 *
 * @copydetails library
 */

int main(int argc, char *argv[]) {
	setlocale (LC_ALL, "");
	bindtextdomain ("prophecies", LOCALE_PATH);
	textdomain ("prophecies");
	
	int x = 6;
	int y = 6;
	
	for(int i = 1; i < argc; i++){
		if(strcmp(argv[i], "--help") == 0 || strcmp(argv[i], "-h") == 0){
			printf(gettext("The game for two players \'Prophecies\' designed by Andy Juell\n\n"
			"How to play:\n"
			"Take turns marking empty cells with either a number or an \'X\'.\n"
			"Each number is a kind of prophecy: a prediction of how many numbers will eventually "
			"appear in that row or column.\n The smallest usable number is 1, and the largest is "
			"the length of the row or column (whichever is larger).\n"
			"An \'X\' simply fills up a spot, ensuring no number appears there.\n"
			"No number can appear twice in a given row or column.\n"
			"If a cell becomes impossible to fill, it is automatically marked with an \'X\'.\n"
			"Play until the board is full.\n"
			"Whoever made the correct prophecy is awarded amount of points equal to a prophecy number.\n"
			"Whoever scores more points is the winner. A tie counts as a second‐player win.\n"
			"\nHow to use:\n"
			"Start by running: prophecies [size <2-9> <2-9>] [options]\n"
			"Use arrow keys or \'wasd\' to move cursor.\n"
			"\nOptions:\n"
			"size <2-9> <2-9> -- amount of rows and columns (6 X 6 by default)\n"
			"--ai -- play against AI\n"
			"--inverse -- special game mode where you need to predict an amount of X\'s instead of numbers\n"
			"--creeper -- replaces playing board with a creeper head\n"
			"--rm-highlight -- removes highlight of correct prophecies at the end of the game\n"));
			return 0;
		}
		else if(strcmp(argv[i], "--size") == 0 || strcmp(argv[i], "-s") == 0){
			if(i + 1 == argc){
				fprintf(stderr, gettext("--size argument must be followed with two integers. Got zero instead.\n"));
				return 1;
			}
			i++;
			y = atoi(argv[i]);
			if(y < 2 || y > 9){
				fprintf(stderr, gettext("First argument of --size must be a number from 2 to 9. Got %s instead.\n"), argv[i]);
				return 1;
			}
			if(i + 1 == argc){
				fprintf(stderr, gettext("--size argument must be followed with two integers. Got one instead.\n"));
				return 1;
			}
			i++;
			x = atoi(argv[i]);
			if(x < 2 || x > 9){
				fprintf(stderr, gettext("Second argument of --size must be a number from 2 to 9. Got %s instead.\n"), argv[i]);
				return 1;
			}
		}
		else if(strcmp(argv[i], "--creeper") == 0)
			arg_creeper = 1;
		else if(strcmp(argv[i], "--inverse") == 0)
			arg_inverse = 1;
		else if(strcmp(argv[i], "--rm-highlight") == 0)
			arg_rm_highlight = 1;
		else if(strcmp(argv[i], "--ai") == 0)
			arg_ai = 1;
		else {
			fprintf(stderr, gettext("Unknown argument %s. Use --help to see available arguments.\n"), argv[i]);
			return 1;
		}
	}
	
	if(arg_creeper == 1) {
		x = 8;
		y = 8;
	}
	
	
    WINDOW *frame, *win, *input;
	
	char c = 0;
	
    initscr();
    noecho();
    cbreak();
       
    curs_set(0);
	
	int window_x = x*5 + 1;
	int window_y = y*2 + 1;
	
	if (window_y + 5 > LINES || window_x > COLS) {
		endwin();
		fprintf(stderr, gettext("Your terminal size is too small to play the game. Try choosing a smaller size with --size argument or scaling terminal's window.\n"));
		return 1;
	}
	
	if (has_colors() == FALSE) {
		endwin();
		fprintf(stderr, gettext("Your terminal does not support color. Unfortunately, you won't be able to play the game without them.\n"));
		return 1;
	}
	
	int dx = (COLS - window_x) / 2;
	int dy = (LINES - window_y) / 2;
	
	int cursor_x = 0;
	int cursor_y = 0;
	
	char **table = malloc(y * sizeof(char*));
	for(int i = 0; i < y; i++)
		table[i] = malloc(x * sizeof(char));
	for(int i = 0; i < y; i++)
		for(int j = 0; j < x; j++)
			table[i][j] = TABLE_EMPTY;
	
	start_color();
	if(arg_creeper == 0) {
		init_pair(FIRST_COLOR, COLOR_MAGENTA, COLOR_BLACK);
		init_pair(SECOND_COLOR, COLOR_CYAN, COLOR_BLACK);
		init_pair(WHITE_COLOR, COLOR_WHITE, COLOR_BLACK);
	} else {
		init_pair(FIRST_COLOR, COLOR_RED, COLOR_BLACK);
		init_pair(SECOND_COLOR, COLOR_YELLOW, COLOR_BLACK);
		init_pair(WHITE_COLOR, COLOR_GREEN, COLOR_BLACK);
	}
	init_pair(GREY_COLOR, COLOR_BLACK, COLOR_BLACK);
	
    frame = newwin(window_y, window_x, dy, dx);
    wattron(frame, COLOR_PAIR(WHITE_COLOR));
    wattron(frame, A_BOLD);
       
    box(frame, 0, 0);
    for(int i = 0; i < y; i++)
		mvwprintw(frame, i*2 + 1, 0, "%d", (i + 1) % 10);
	for(int i = 0; i < x; i++)
		mvwprintw(frame, 0, i*5 + 3, "%c", i + 'A');
    wrefresh(frame);

    win = newwin(window_y - 2, window_x - 2, dy+1, dx+1);
    wattron(win, COLOR_PAIR(WHITE_COLOR));
    wattron(win, A_BOLD);
    for(int i = 0; i < y; i++){
		for(int j = 0; j < x - 1; j++)
			wprintw(win, "  .  ");
		wprintw(win, "  .\n\n");
	}
	
	int placed_symbols = 0;
	
	if(arg_creeper == 1) {
		wattron(win, COLOR_PAIR(GREY_COLOR));
		place_x(win, 2, 1, table, &placed_symbols);
		place_x(win, 2, 2, table, &placed_symbols);
		place_x(win, 3, 1, table, &placed_symbols);
		place_x(win, 2, 5, table, &placed_symbols);
		place_x(win, 2, 6, table, &placed_symbols);
		place_x(win, 3, 6, table, &placed_symbols);
		place_x(win, 4, 3, table, &placed_symbols);
		place_x(win, 4, 4, table, &placed_symbols);
		place_x(win, 5, 2, table, &placed_symbols);
		place_x(win, 5, 5, table, &placed_symbols);
		place_x(win, 7, 2, table, &placed_symbols);
		place_x(win, 7, 5, table, &placed_symbols);
		init_pair(5, COLOR_WHITE, COLOR_BLACK);
		wattron(win, COLOR_PAIR(5));
		place_x(win, 3, 2, table, &placed_symbols);
		place_x(win, 3, 5, table, &placed_symbols);
		place_x(win, 5, 3, table, &placed_symbols);
		place_x(win, 5, 4, table, &placed_symbols);
		place_x(win, 6, 2, table, &placed_symbols);
		place_x(win, 6, 3, table, &placed_symbols);
		place_x(win, 6, 4, table, &placed_symbols);
		place_x(win, 6, 5, table, &placed_symbols);
	}
	
	wrefresh(win);
	
	input = newwin(2, COLS - dx, dy+window_y+1, dx);
	wattron(input, A_BOLD);
	keypad(input, TRUE);

    int turn_cnt = 0;
    update_turn_order_caption(win, input, turn_cnt, cursor_y, cursor_x);
    print_available_moves(input, cursor_y, cursor_x, y, x, table);
       
    while (placed_symbols < x*y && (c = wgetch(input)) != 27) {
		if((c == 3 || c == 'w') && cursor_y > 0) { //up 
			move_cursor(win, &cursor_y, &cursor_x, -1, 0);
		} else if((c == 2 || c == 's') && cursor_y < y - 1) { //down 
			move_cursor(win, &cursor_y, &cursor_x, 1, 0);
		} else if((c == 5 || c == 'd') && cursor_x < x - 1) { //right 
			move_cursor(win, &cursor_y, &cursor_x, 0, 1);
		} else if((c == 4 || c == 'a') && cursor_x > 0) { //left 
			move_cursor(win, &cursor_y, &cursor_x, 0, -1);
		}
		else if(c - '0' > 0 && c - '0' <= MAX && table[cursor_y][cursor_x] == '.'){
			int *available_moves = get_available_moves(cursor_y, cursor_x, y, x, table);
			if (available_moves[c - '0' - 1] == 0) {
				place_number(win, c - '0', turn_cnt, cursor_y, cursor_x, table, &placed_symbols);
				turn_cnt++;
				wattron(win, COLOR_PAIR(WHITE_COLOR));
				fill_impossible_moves(win, y, x, table, &placed_symbols);
				update_turn_order_caption(win, input, turn_cnt, cursor_y, cursor_x);
				if(arg_ai == 1 && placed_symbols < x*y) {
					int score = ai_make_best_turn(win, &cursor_y, &cursor_x, y, x, table, &placed_symbols);
					turn_cnt++;
					wattron(win, COLOR_PAIR(WHITE_COLOR));
					fill_impossible_moves(win, y, x, table, &placed_symbols);
					update_turn_order_caption(win, input, turn_cnt, cursor_y, cursor_x);
					mvwprintw(input, 1, 0, "%d", score);
				}
			} else {
				mvwprintw(input, 0, 0, "                         ");
				mvwprintw(input, 0, 0, gettext("No number can appear twice in a given row or column."));
			}
			free(available_moves);
		}
		else if(c == 'x' && table[cursor_y][cursor_x] == '.') {
			turn_cnt++;
			wattron(win, COLOR_PAIR(WHITE_COLOR));
			place_x(win, cursor_y, cursor_x, table, &placed_symbols);
			update_turn_order_caption(win, input, turn_cnt, cursor_y, cursor_x);
			if(arg_ai == 1 && placed_symbols < x*y) {
				ai_make_best_turn(win, &cursor_y, &cursor_x, y, x, table, &placed_symbols);
				turn_cnt++;
				wattron(win, COLOR_PAIR(WHITE_COLOR));
				fill_impossible_moves(win, y, x, table, &placed_symbols);
				update_turn_order_caption(win, input, turn_cnt, cursor_y, cursor_x);
			}
		}
		print_available_moves(input, cursor_y, cursor_x, y, x, table);
    }
       
    if (placed_symbols == x*y) {
		int first_score = 0;
		int second_score = 0;
		
		mvwprintw(win, WIN_CURSOR_Y, WIN_CURSOR_X, " ");
		
		wclear(input);
		wattron(win, COLOR_PAIR(GREY_COLOR));
		
		int **row_col_cnt = get_row_col_cnt(y, x, table);
		
		if(arg_inverse == 1){
			int *tmp = NUM_ROW_CNT;
			NUM_ROW_CNT = X_ROW_CNT;
			X_ROW_CNT = tmp;
			tmp = NUM_COL_CNT;
			NUM_COL_CNT = X_COL_CNT;
			X_COL_CNT = tmp;
		}
		
		for(int i = 0; i < y; i++)
			for(int j = 0; j < x; j++) {
				if(table[i][j] != TABLE_X && table[i][j] % 10 == NUM_ROW_CNT[i]) {
					if (table[i][j] / 10 == 0)
						first_score += table[i][j];
					else
						second_score += table[i][j] % 10;
				}
				if(table[i][j] != TABLE_X && table[i][j] % 10 == NUM_COL_CNT[j]) {
					if (table[i][j] / 10 == 0)
						first_score += table[i][j];
					else
						second_score += table[i][j] % 10;
				}
				if(arg_rm_highlight == 0) {
					if(table[i][j] == TABLE_X)
						place_x(win, i, j, table, &placed_symbols);
					else if (table[i][j] % 10 != NUM_ROW_CNT[i] && table[i][j] % 10 != NUM_COL_CNT[j])
						place_number(win, table[i][j] % 10, 0, i, j, table, &placed_symbols);
				}
			}
			
		wrefresh(win);
		
		free(NUM_ROW_CNT);
		free(NUM_COL_CNT);
		free(X_ROW_CNT);
		free(X_COL_CNT);
		free(row_col_cnt);
		
		wattron(input, COLOR_PAIR(FIRST_COLOR));
		wprintw(input, "%d", first_score);
		wattron(input, COLOR_PAIR(WHITE_COLOR));
		wprintw(input, " vs ");
		wattron(input, COLOR_PAIR(SECOND_COLOR));
		wprintw(input, "%d", second_score);
		
		if(first_score > second_score) {
			wattron(input, COLOR_PAIR(FIRST_COLOR));
			if(arg_ai == 0)
				wprintw(input, gettext("   First player won!"));
			else
				wprintw(input, gettext("   You won!"));
		} else {
			wattron(input, COLOR_PAIR(SECOND_COLOR));
			if(arg_ai == 0)
				wprintw(input, gettext("   Second player won!"));
			else
				wprintw(input, gettext("   AI won."));
		}
		
		c = wgetch(input);
	}
     
	delwin(win);
    delwin(frame);
    delwin(input);
    endwin();
    for(int i = 0; i < y; i++)
		free(table[i]);
	free(table);
    return 0;
}
