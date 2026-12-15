#include <cjson/cJSON.h>
#include "struct_ops.h"

#ifndef PARSE_JSON_H
#define PARSE_JSON_H

int get_size(FILE *jptr);
char** get_subjects_by_id(FILE *jtpr);
Meaning** parse_meanings(cJSON *array);
Auxiliary_Meaning** parse_auxs(cJSON *array);
Reading** parse_readings(cJSON *array);
Context_Sentence** parse_contexts(cJSON *array);

#endif
