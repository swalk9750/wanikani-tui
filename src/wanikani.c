#include <stdio.h>
#include <curl/curl.h>
#include "api_calls.h"
#include "build_deck.h"
#include "reviews.h"

int main(void){
	call_reviews();
	call_lessons();
	FILE *aptr = fopen("cache/review.json", "rb+");
	FILE *sptr = fopen("cache/review-cards.json", "rb+");
	Deck *deck = build_deck(aptr, sptr);
	fclose(aptr);
	fclose(sptr);
	deck_del(deck);
	return 0;
}
