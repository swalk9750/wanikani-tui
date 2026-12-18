#include <cjson/cJSON.h>
#include "struct_ops.h"

#ifndef PARSE_JSON_H
#define PARSE_JSON_H

int get_size(FILE *jptr);
char** get_subjects_by_id(FILE *jtpr);
void synthesize(Card *card, FILE *aptr, FILE *sptr);

#endif
