/**
 * @file struct_ops.h
 * @brief contains useful macros for the structs defined in struct_ops.c, and the prototypes for the functions in the same file
 *
 * @author Samantha Walk <sw7640@proton.me>
 */
#ifndef STRUCT_OPS_H
#define STRUCT_OPS_H
#include <stdint.h>
#include <stdbool.h>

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
	//timestamps
	uint32_t available;
	uint32_t burned;
	uint32_t created;
	uint32_t passed;
	uint32_t resurrected;
	uint32_t started;
	uint32_t unlocked;
	uint32_t hidden;
	uint32_t updated;
	
	//ids
	uint32_t assignment_id;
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
			uint16_t *kanji_ids;
			//images, eventually
		} radical;
		struct {
			uint16_t *vocab_ids;
			uint16_t *radical_ids;
			uint16_t *similar_ids;
			char *meaning_hint;
			char *reading_hint;
			char *reading_mnemonic;
			Reading *readings;
		} kanji;
		struct {
			uint16_t *kanji_ids;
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
 * @param size the number of cards in the deck
 * @return Deck* deck of review or lesson cards
 */
Deck* deck_init(uint16_t size);

/**
 * frees all memory associated with a deck
 * @param deck the deck to be freed
 */
void del(Deck *deck);
#endif
