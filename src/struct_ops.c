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
#include "constants.h"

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
	deck -> size = num;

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
				if (current.type_data.kanji.reading_mnemonic != NULL){
					free(current.type_data.kanji.reading_mnemonic);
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
					free(current.type_data.vocab.reading_mnemonic);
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
