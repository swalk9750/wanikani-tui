#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <cjson/cJSON.h>
#include "file_ops.h"
#include "struct_ops.h"
#include "parse_json.h"

#define DECK_MAX_SIZE 500

/**
 * creates the basic structure of a study deck. initializes the memory for the deck and each card, including memory dependent on card type
 * @param data cJSON dataset from which the number of cards and the type of each card is to be found
 * @return Deck* the deck of cards
 */ 
Deck* deck_skeleton(cJSON *data){
	cJSON *total_count = cJSON_GetObjectItemCaseSensitive(data, "total_count");
	cJSON *outer_data = cJSON_GetObjectItemCaseSensitive(data, "data");
	if (total_count != NULL){
		int idx = 0;
		int size = total_count -> valueint > DECK_MAX_SIZE ? DECK_MAX_SIZE : total_count -> valueint;
		Deck *deck = deck_init(size);
		cJSON *item;

		cJSON_ArrayForEach(item, outer_data){ 
			cJSON *inner_data = cJSON_GetObjectItemCaseSensitive(item, "data");
			cJSON *subject_type = cJSON_GetObjectItemCaseSensitive(inner_data, "subject_type");
			if (subject_type != NULL && cJSON_IsString(subject_type)){
				(deck -> cards)[idx] = card_init(subject_type -> valuestring);
			}
			else {
				fprintf(stderr, "ERROR: Failed to parse JSON file: key 'subject_type' is either not present or corresponds to an unexpected value.\n");
				return NULL;
			}
		}
		return deck;
	}
	fprintf(stderr, "ERROR: Failed to parse JSON file: key 'total_count' is either not present or corresponds to an unexpected value.\n");
	return NULL;
}

/**
 * traverses the provided cJSON dataset. assumes it follows the structures shown in WaniKani's API documentation
 * @param deck the study deck the parsed data is to be entered into
 * @param data the dataset to traverse - must conform to either the assignment or subject data structure specifications
 * @return int 0 if the operation was carried out successfully, 1 otherwise
 */
int data_traverse(Deck *deck, cJSON *data){
	int idx = 0;
	cJSON *entry = NULL;

	cJSON_ArrayForEach(entry, data){
		cJSON *array = cJSON_GetObjectItemCaseSensitive(entry, "data");
		cJSON *item;
		cJSON_ArrayForEach(item, array){
			Card *card = (deck -> cards)[idx];
			char *key = item -> string;
			void *ptr = card_member(card, key);
			if (ptr != NULL){
				if (cJSON_IsString(item)){
					char **str_ptr = (char **) ptr;
					char *strval = item -> valuestring;
					*str_ptr = calloc(strlen(strval), sizeof(char));
					strcpy(*str_ptr, strval);
				}
				else if (cJSON_IsNumber(item)){
					int **numptr = (int **) ptr;
					*numptr = calloc(1, sizeof(int));
					**numptr = item -> valueint;
				}
				else if (cJSON_IsArray(item)){
					int arr_size = cJSON_GetArraySize(item);
					int *size_ptr = card_member(card, key);
					if (ptr != NULL){
						if (!strcmp(key, "meanings")){
							Meaning ***meaning_ptr = (Meaning ***) ptr;
							*meaning_ptr = parse_meanings(item);
							int *meaning_size_ptr = (int *) size_ptr;
							meaning_size_ptr = calloc(1, sizeof(int));
							*meaning_size_ptr = arr_size;
						}
						else if (!strcmp(key, "auxiliary_meanings")){
							Auxiliary_Meaning ***aux_ptr = (Auxiliary_Meaning ***) ptr;
							*aux_ptr = parse_auxs(item);
							int *aux_size_ptr = (int *) size_ptr;
							aux_size_ptr = calloc(1, sizeof(int));
							*aux_size_ptr = arr_size;
						}
						else if (!strcmp(key, "readings")){
							Reading ***reading_ptr = (Reading ***) ptr;
							*reading_ptr = parse_readings(item);
							int *reading_size_ptr = (int *) size_ptr;
							reading_size_ptr = calloc(1, sizeof(int));
							*reading_size_ptr = arr_size;
						}
						else if (!strcmp(key, "context_sentences")){
							Context_Sentence ***context_ptr = (Context_Sentence ***) ptr;
							*context_ptr = parse_contexts(item);
							int *context_size_ptr = (int *) size_ptr;
							context_size_ptr = calloc(1, sizeof(int));
							*context_size_ptr = arr_size;
						}
						else if (!strcmp(key, "parts_of_speech")){
							char ***parts_ptr = (char ***) ptr;
							int arr_idx = 0;
							cJSON *part;
							cJSON_ArrayForEach(part, item){
								char *current_str = *(*(parts_ptr) + arr_idx);
								if (part != NULL && cJSON_IsString(part)){
									strcpy(current_str, part -> valuestring);
								}
								idx++;
							}
							int *parts_size_ptr = (int *) size_ptr;
							parts_size_ptr = calloc(1, sizeof(int));
							*parts_size_ptr = arr_size;
							cJSON_Delete(part);
						}
					}
				}	
			}
		}
		idx++;
	}
	cJSON_Delete(entry);
	return 0;
}

/**
 * builds a study deck from the information contained in aptr and sptr
 * @param aptr pointer to the json file containing assignment information
 * @param sptr pointer to the json file containing subject information
 * @return Card** a deck of cards to study
 */
Deck* build_deck(FILE *aptr, FILE *sptr){
	Deck *deck = NULL;

	//null guard
	if (aptr != NULL && sptr != NULL){
		//determines the size of the files, allocates appropriate buffer, null-terminated string
		long int a_size = file_size(aptr);
		long int s_size = file_size(sptr);
		char *a_buffer = calloc(a_size + 1, sizeof(char));
		char *s_buffer = calloc(s_size + 1, sizeof(char));
		if (fread(a_buffer, sizeof(char), a_size / sizeof(char), aptr) != ((a_size + 1) * sizeof(char) - 1)){
			return NULL;
		}
		if (fread(s_buffer, sizeof(char), s_size / sizeof(char), sptr) != ((s_size + 1) * sizeof(char) - 1)){
			return NULL;
		}
		a_buffer[a_size] = '\0';
		s_buffer[s_size] = '\0';

		//begins cJSON parsing procedure
		cJSON *a_json = cJSON_Parse(a_buffer);	
		cJSON *s_json = cJSON_Parse(s_buffer);
		if (a_json == NULL || s_json == NULL){
			const char *err_ptr = cJSON_GetErrorPtr();
			if (err_ptr != NULL) {
				printf("JSON parse error %s\n", err_ptr);
			}
			cJSON_Delete(a_json);
			cJSON_Delete(s_json);
			return NULL;
		}
		else {
			deck = deck_skeleton(a_json);
			//initializing json traversal vars, deck var
			cJSON *a_data = cJSON_GetObjectItemCaseSensitive(a_json, "data");
			cJSON *s_data = cJSON_GetObjectItemCaseSensitive(s_json, "data");
			//traversing assignment/subject json structures, putting information into each respective card
			
			if (data_traverse(deck, a_data) + data_traverse(deck, s_data) != 0){
				return NULL;
			}
		}
	}
	return deck;
}
