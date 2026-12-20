#include <stdio.h>
#include <curl/curl.h>
#include "api_calls.h"
#include "build_deck.h"
#include "reviews.h"
#include "constants.h"
#include "tui.h"

int main(void){
	tui();
	/*call_reviews();
	call_lessons();
	FILE *aptr = fopen("cache/review.json", "rb+");
	FILE *sptr = fopen("cache/review-cards.json", "rb+");
	Deck *deck = build_deck(aptr, sptr);
	fclose(aptr);
	fclose(sptr);
	del(deck);*/
	return 0;
}
