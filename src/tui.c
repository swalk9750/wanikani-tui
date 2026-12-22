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
 * basic window/subwindow arrangement
 * @return WINDOW** array of two pointers to initialized WINDOW objects
 */
WINDOW** init_windows(void){
	//get screen size, alloc memory
	int x, y;
	getmaxyx(stdscr, y, x);
	WINDOW **out = calloc(2, sizeof(WINDOW *));

	//create windows, borders
	out[0] = newwin(y, x, 0, 0);
	out[1] = derwin(out[0], 5, 60, y / 2, x / 3);
	box(out[0], 0, 0);
	box(out[1], 0, 0);

	return out;
}

/**
 * handles application of colors to the menu, if applicable
 * @param menu the menu to be colored
 */
void color_menu(MENU *menu){
	if (has_colors() == TRUE){
		start_color();
		init_pair(1, COLOR_RED, COLOR_BLACK);
		init_pair(2, COLOR_BLUE, COLOR_BLACK);
		init_pair(3, COLOR_WHITE, COLOR_BLACK);
		set_menu_fore(menu, COLOR_PAIR(1));
		set_menu_back(menu, COLOR_PAIR(2));
		set_menu_grey(menu, COLOR_PAIR(3));
	}
	return;
}

/**
 * creates a list of ITEM * pointers from a provided array of string pairs
 * @param items the string pairs to convert
 * @param size the size of the list
 * @return ITEM** array of pointers
 */
ITEM** init_items(const char *items_str[3][2], uint16_t size){
	uint16_t idx = 0;
	ITEM **items = (ITEM **) calloc(size + 1, sizeof(ITEM *));
	while (idx < size){
		items[idx] = new_item(items_str[idx][0], items_str[idx][1]);
		idx++;
	}
	items[size] = NULL;
	return items;
}

/**
 * standardized function for creating a menu
 * @param items array of string item-description pairs
 * @param size the number of items in the array
 * @param win the main window to draw the menu to
 * @param sub the subwindow the menu should occupy
 * @return MENU* the finished menu
 */ 
MENU* init_menu(ITEM **menu_items, WINDOW *win, WINDOW *sub){
	MENU *menu;
	menu = new_menu(menu_items);
	set_menu_win(menu, win);
	set_menu_sub(menu, sub);
	color_menu(menu);
	post_menu(menu);
	wrefresh(win);
	return menu;
}

/**
 * frees the memory associated with the provided menu and items
 * @param menu the menu to be deleted
 * @param items the items in the above menu
 * @param win the window to be refreshed
 */
void del_menu(MENU *menu, ITEM **items, WINDOW *win){
	if (menu != NULL && items != NULL && win != NULL){
		uint16_t idx = 0;
		unpost_menu(menu);
		while (items[idx] != NULL){
			free_item(items[idx]);
		}
		free_menu(menu);
		wrefresh(win);
	}
	return;
}

/**
 * creates the lessons ui
 * @return uint_16t the number of lessons completed
 */
uint16_t lessons(MENU *menu, ITEM **items, WINDOW *win){
	del_menu(menu, items, win);
	mvwprintw(win, 7, 0, "This worked as intended!\n");
	wrefresh(win);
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
 * primary menu navigation loop
 * @param menu the pre-initialized menu to be navigated
 * @param win the pre-initialized window in which the menu is located
 * @return uint8_t the integer value representing the next location to go to
 */
uint8_t nav_loop(MENU *menu, WINDOW *win, ITEM **items){
	keypad(win, TRUE);
	int ch;
	bool open = true;
	open = 1;
	while (open){
		ch = wgetch(win);
		switch (ch){
			case 'q':
				open = false;
				break;
			case '\n':
				open = false;
				uint16_t (*handler)(MENU *, ITEM **, WINDOW *) = item_userptr(current_item(menu));
				handler(menu, items, win);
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
	return 0;
}

/**
 * creates the main menu, displayed when the program is launched
 * @return int 0 if the main menu was left correctly, 1 otherwise
 */
int main_menu(void){
	uint8_t next;
	//defines menu items, descriptions
	const char *itemtext[3][2] = {
		{"[Lessons]", "Learn new radicals, kanji, and vocabulary."},
		{"[Reviews]", "Study items you've already encountered."},
		{"[Settings]", "Modify program settings."}
	};

	//init windows, items, menu
	WINDOW **windows = init_windows();
	WINDOW *main = windows[0];
	WINDOW *sub = windows[1];
	ITEM **menu_items = init_items(itemtext, 3);
	MENU *menu = init_menu(menu_items, main, sub);

	//item selection handling
	set_item_userptr(menu_items[0], lessons);
	set_item_userptr(menu_items[1], reviews);
	set_item_userptr(menu_items[2], settings);

	//loop navigation until function ends
	next = nav_loop(menu, main, menu_items);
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
