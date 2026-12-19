/**
 * @file parse_json.h
 * @brief header file containing function prototypes for useful JSON-parsing tools
 *
 * @author Samantha Walk <sw7640@proton.me>
 */
#include <cjson/cJSON.h>
#include "struct_ops.h"

#ifndef PARSE_JSON_H
#define PARSE_JSON_H

cJSON* parse(FILE *jptr);
uint16_t* get_ids(cJSON *data, char *key);
char* get_string(cJSON *data, char *key);
char** get_parts_of_speech(cJSON *data);
Reading* get_readings(cJSON *data);
Sentence* get_sentences(cJSON *data);
uint16_t get_size(FILE *jptr);
char** get_subjects_by_id(FILE *jtpr);
void assignment_dates(Card *card, cJSON *data);
void assignment_categorization(Card *card, cJSON *data);
void assignment_data(Card *card, cJSON *data);
void subject_radical(Card *card, cJSON *data);
void subject_kanji(Card *card, cJSON *data);
void subject_vocab(Card *card, cJSON *data);
void subject_kana_vocab(Card *card, cJSON *data);
void subject_type(Card *card, cJSON *data);
void subject_data(Card *card, cJSON *data);
void synthesize(Card *card, FILE *aptr, FILE *sptr);

#endif
