#include <cjson/cJSON.h>
#include "struct_ops.h"
#ifndef BUILD_DECK_H
#define BUILD_DECK_H

Card** deck_skeleton(cJSON *data);
int data_traverse(Card **deck, cJSON *data);
Card** build_deck(FILE *aptr, FILE *sptr);

#endif
