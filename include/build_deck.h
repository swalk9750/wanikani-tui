#include <cjson/cJSON.h>
#include "struct_ops.h"
#ifndef BUILD_DECK_H
#define BUILD_DECK_H

Deck* deck_skeleton(cJSON *data);
int data_traverse(Deck *deck, cJSON *data);
Deck* build_deck(FILE *aptr, FILE *sptr);

#endif
