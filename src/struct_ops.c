/**
 * @file struct_ops.c
 * @brief defines structures used throughout this program in full, and operations that may be done on them
 *
 * @author Samantha Walk <sw7640@proton.me>
 */
#include <stdlib.h>
#include <stdbool.h>
#include <string.h>
#include "struct_ops.h"

//auxiliary meanings can be blacklisted or whitelisted
#define BLACKLIST false
#define WHITELIST true

//time bit-shift offsets
/**
 * date/time information is stored in a uint32_t variable, always. it uses the following format:
 * 000000	0000	00000	00000	000000	000000
 * YEAR		MONTH	DAY		HOUR	MINUTE	SECOND
 * this is to say, YEAR is represented by bits 31-26, MONTH by 25-22, DAY by 21-17, HOUR by 16-12, MINUTE by 11-6, and SECOND by 5-0
 * why did i do it this way? wanted to. don't ever question me
 * to make this easier to use, bit masks are defined below
 *
 * notes:
 * 	- YEAR 000000 is the year 2000 CE in the gregorian calendar
 * 	- a time value of 00000000000000000000000000000000 is treated as N/A or NULL, since it's unlikely you have any card data from 12 years before the app existed
 */
#define YEAR 26
#define MONTH 22
#define DAY 17
#define HOUR 12
#define MINUTE 6
#define SECOND 0

#define NONE 0

//card types - four different types, plus one flag for uninitialized type
#define UNSET 0
#define RADICAL 1
#define KANJI 2
#define VOCAB 3
#define KANA_VOCAB 4

//four supplemental structs: meaning, auxiliary meaning, context sentence, and reading
typedef struct Meaning {
	char *meaning;
	bool accepted;
	bool main;
} Meaning;

typedef struct Aux {
	char *meaning;
	bool list;
} Aux;

typedef struct Sentence {
	char *ja;
	char *en;
} Sentence;

typedef struct Reading {
	char *reading;
	bool accepted;
	bool main;
	uint8_t type;
} Reading;

//the real meat and potatoes. stores all the information pertinent to a given card; note the format guidelines for time/date defined above
//"passing" a card occurs when a card reaches SRS Stage 5, and "burning" when a card reaches SRS Stage 9
typedef struct Card {
	//dates
	uint32_t available;
	uint32_t burned;
	uint32_t created;
	uint32_t passed;
	uint32_t resurrected;
	uint32_t started;
	uint32_t unlocked;
	uint32_t hidden;
	
	//ids
	uint16_t subject_id;
	uint16_t srs_id;
	
	//misc. info
	uint16_t lesson_pos;
	uint8_t srs_stage;
	uint8_t level;
	char *url;
	char *slug;
	char *chars;
	
	//meanings
	Meaning *meanings;
	Aux *auxs;

	//type-specific info
	uint8_t type;
	union {
		struct {
			uint16_t kanji_ids;
			//images, eventually
		} radical;
		struct {
			uint16_t vocab_ids;
			uint16_t radical_ids;
			uint16_t similar_ids;
			char *meaning_hint;
			char *reading_hint;
			char *reading_mnemonic;
			Reading *readings;
		} kanji;
		struct {
			uint16_t kanji_ids;
			char *meaning_mnemonic;
			char *reading_mnemonic;
			char **speech_parts;
			Reading *readings;
			Sentence *sentences;
			//audio, eventually
		} vocab;
		struct {
			char *meaning_mnemonic;
			char **speech_parts;
			Sentence *sentences;
			//audio, eventually
		} kana;

	} type_data;
	
} Card;

//overarching struct to hold reviews/lessons in
typedef struct Deck {
	Card *cards;
	uint16_t size;
} Deck;

/**
 * creates an object of type Deck and returns a pointer to it
 * @param size the number of cards in the deck, or 500 if it is too big
 * @return Deck* deck of review or lesson cards
 */
Deck* deck_init(uint16_t size){
	uint16_t num = size > DECK_MAX_SIZE ? DECK_MAX_SIZE : size;

	//init memory
	Deck *deck = malloc(1 * sizeof(Deck));
	Card *cards = malloc(num * sizeof(Card));
	
	//init each card in the deck - all are treated as generic, so no type data is set
	for (uint16_t i=0; i<num; i++){
		cards[i].available = NONE;
		cards[i].burned = NONE;
		cards[i].created = NONE;
		cards[i].passed = NONE;
		cards[i].resurrected = NONE;
		cards[i].unlocked = NONE;
		cards[i].hidden = NONE;
		cards[i].subject_id = NONE;
		cards[i].srs_id = NONE;
		cards[i].lesson_pos = NONE;
		cards[i].srs_stage = NONE;
		cards[i].level = NONE;
		cards[i].url = NULL;
		cards[i].slug = NULL;
		cards[i].chars = NULL;
		cards[i].meanings = NULL;
		cards[i].auxs = NULL;
		cards[i].type = UNSET; 
	}

	//set deck state vars
	deck -> cards = cards;
	deck -> num = size;

	return deck;
}

/**
 * frees all memory associated with a deck
 * @param deck the deck to be freed
 */
void del(Deck *deck){
	for (int i=0; i<(deck -> size); i++){
		Card current = *(deck -> cards + i);
		if (current.url != NULL){
			free(current.url);
		}
		if (current.slug != NULL){
			free(current.slug);
		}	
		if (current.chars != NULL){
			free(current.chars);
		}
		if (current.meanings != NULL){
			free(current.meanings);
		}
		if (current.auxs != NULL){
			free(current.auxs);
		}
		switch (current.type){
			case UNSET:
			case RADICAL:
				break;
			case KANJI:
				if (current.type_data.kanji.reading_hint != NULL){
					free(current.type_data.kanji.reading_hint);
				}
				if (current.type_data.kanji.meaning_hint != NULL){
					free(current.type_data.kanji.meaning_hint);
				}
				if (current.type_data.kanji.meaning_mnemonic != NULL){
					free(current.type_data.kanji.meaning_mnemonic);
				}
				if (current.type_data.kanji.readings != NULL){
					free(current.type_data.kanji.readings);
				}
				break;
			case VOCAB:
				if (current.type_data.vocab.meaning_mnemonic != NULL){
					free(current.type_data.vocab.meaning_mnemonic);
				}
				if (current.type_data.vocab.reading_mnemonic != NULL){
					free(current.type.data.vocab.reading_mnemonic);
				}
				if (current.type_data.vocab.speech_parts != NULL){
					int v = 0;
					while (current.type_data.vocab.speech_parts[v] != NULL){
						free(current.type_data.vocab.speech_parts[v]);
						v++;
					}
					free(current.type_data.vocab.speech_parts);
				}
				if (current.type_data.vocab.readings != NULL){
					free(current.type_data.vocab.readings);
				}
				if (current.type_data.vocab.sentences != NULL){
					free(current.type_data.vocab.sentences);
				}
				break;
			case KANA_VOCAB:
				if (current.type_data.kana.meaning_mnemonic != NULL){
					free(current.type_data.kana.meaning_mnemonic);
				}
				if (current.type_data.kana.speech_parts != NULL){
					int k = 0;
					while (current.type_data.kana.speech_parts[k] != NULL){
						free(current.type_data.kana.speech_parts[k]);
					}
					free(current.type_data.kana.speech_parts);
				}
				if (current.type_data.kana.sentences != NULL){
					free(current.type_data.kana.sentences);
				}
				break;
		}
	}
	free(deck -> cards);
	free(deck);
	return;
}
