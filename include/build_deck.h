#include <cjson/cJSON.h>
#include "struct_ops.h"
#ifndef BUILD_DECK_H
#define BUILD_DECK_H

uint32_t convert_time(char *time);
Deck *build_deck(FILE *aptr, FILE *sptr);

#endif
