/**
 * @file build_deck.h
 * @brief header file containing function prototypes useful for creating a study deck for WaniKani
 *
 * @author Samantha Walk <sw7640@proton.me>
 */
#ifndef BUILD_DECK_H
#define BUILD_DECK_H
#include "struct_ops.h"

uint32_t convert_time(char *time);
Deck *build_deck(FILE *aptr, FILE *sptr);

#endif
