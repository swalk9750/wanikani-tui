/**
 * @file tui.c
 * @brief terminal user interface for the wanikani spaced-repetition kanji studying tool
 *
 * @author Samantha Walk <sw7640@proton.me>
 */
#include <curses.h>
#include <panel.h>
#include <stdlib.h>
#include "constants.h"

//this is my first go at using ncurses so if the code is kinda shite, uh, sorry

/**
 * creates the main menu, displayed when the program is launched
 * @return int 0 if the main menu was left correctly, 1 otherwise
 */
int main_menu(void){
	//sets up ncurses for navigating with the arrow keys
	cbreak();
	noecho();
	keypad(stdscr, TRUE);
	
	//inits ui vars
	WINDOW window = newwin(40, 20, 0, 0);
	const char *itemtext[3][2] = {
		{"Lessons", "Learn new radicals, kanji, and vocabulary."},
		{"Reviews", "Study items you've already encountered."},
		{"Settings", "Modify program settings."}
	};
	ITEM **menu_items = (ITEM **) calloc(3, sizeof(ITEM *));
	for (int i=0; i<3; i++){
		menu_items[i] = new_item(itemtext[i][0], itemtext[i][1]);
	}
	MENU *menu = new_menu(menu_items);
	post_menu(menu);
}

/**
 * function creating and running the user interface window
 * @return int 0 if the program exited correctly, or 1 if it did not
 */
int tui(void){
	initscr();
	main_menu();
	endwin();
	return 0;
}
