/**
 * @file tui.c
 * @brief terminal user interface for the wanikani spaced-repetition kanji studying tool
 *
 * @author Samantha Walk <sw7640@proton.me>
 */
#include <curses.h>
#include <menu.h>
#include <panel.h>
#include <stdlib.h>
#include "constants.h"

//this is my first go at using ncurses so if the code is kinda shite, uh, sorry

/**
 * creates the lessons ui
 * @return uint_16t the number of lessons completed
 */
uint16_t lessons(void){
	return 0;
}

/**
 * creates the reviews ui
 * @return uint16_t the number of reviews completed
 */
uint16_t reviews(void){
	return 0;
}

/**
 * creates the settings menu
 * @return int 0 if the menu exited correctly, 1 otherwise
 */
int settings(void){
	return 0;
}

/**
 * creates the main menu, displayed when the program is launched
 * @return int 0 if the main menu was left correctly, 1 otherwise
 */
int main_menu(void){
	//init window, menu-defining vars
	int x, y, mx, my;
	WINDOW *win;
	WINDOW *menu_win;
	MENU *menu;
	ITEM **menu_items = (ITEM **) calloc(4, sizeof(ITEM *));
	const char *itemtext[3][2] = {
		{"[Lessons]", "Learn new radicals, kanji, and vocabulary."},
		{"[Reviews]", "Study items you've already encountered."},
		{"[Settings]", "Modify program settings."}
	};
	for (int i=0; i<3; i++){
		menu_items[i] = new_item(itemtext[i][0], itemtext[i][1]);
	}
	menu_items[3] = NULL;
	menu = new_menu(menu_items);
	getmaxyx(stdscr, y, x);

	if (has_colors() == TRUE){
		start_color();
		init_pair(1, COLOR_RED, COLOR_BLACK);
		init_pair(2, COLOR_BLUE, COLOR_BLACK);
		init_pair(3, COLOR_WHITE, COLOR_BLACK);
		set_menu_fore(menu, COLOR_PAIR(1));
		set_menu_back(menu, COLOR_PAIR(2));
		set_menu_grey(menu, COLOR_PAIR(3));
	}

	win = newwin(y, x, 0, 0);
	menu_win = derwin(win, 5, 60, y / 2, x / 3);
	box(win, 0, 0);
	box(menu_win, 0, 0);
	set_menu_win(menu, win);
	set_menu_sub(menu, menu_win);
	wmove(win, 1, 1);
	keypad(win, TRUE);
	post_menu(menu);
	wrefresh(win);
		
	int open = 1;
	int next = 0;
	int ch;
	while (open){
		ch = wgetch(win);
		switch (ch){
			case '\r':

				open = 0;
				break;
			case KEY_UP:
				menu_driver(menu, REQ_PREV_ITEM);
				break;
			case KEY_DOWN:
				menu_driver(menu, REQ_NEXT_ITEM);
				break;
		}
		wrefresh(win);
	}

	unpost_menu(menu);
	for (int i=0; i<3; i++){
		free_item(menu_items[i]);
	}
	free_menu(menu);
	return 0;
}

/**
 * function creating and running the user interface window
 * @return int 0 if the program exited correctly, or 1 if it did not
 */
int tui(void){
	initscr();
	noecho();
	nonl();
	keypad(stdscr, TRUE);
	cbreak();

	main_menu();
	endwin();
	echo();
	return 0;
}
