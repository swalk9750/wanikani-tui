#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <cjson/cJSON.h>
#include "file_ops.h"
#include "struct_ops.h"
#include "parse_json.h"

#define DECK_MAX_SIZE 500
#define PART_SPEECH_SIZE 32

/**
 * creates the basic structure of a study deck. initializes the memory for the deck and each card, including memory dependent on card type
 * @param data cJSON dataset from which the number of cards and the type of each card is to be found
 * @return Deck* the deck of cards
 */ 
Deck* deck_skeleton(cJSON *data){
	//creates cJSON objs representing size of deck, outermost "data" data structure (creative name, i know, but not my choice)
	cJSON *total_count = cJSON_GetObjectItemCaseSensitive(data, "total_count");
	cJSON *outer_data = cJSON_GetObjectItemCaseSensitive(data, "data");

	//null guard
	if (total_count != NULL && data != NULL){
		//defines deck traversal idx var, inits memory for deck
		int idx = 0;
		Deck *deck = deck_init(total_count -> valueint > DECK_MAX_SIZE ? DECK_MAX_SIZE : total_count -> valueint);
		
		//defines pointer for cJSON_ArrayForEach func to put item data into
		cJSON *item;

		//traverse
		cJSON_ArrayForEach(item, outer_data){ 
			//creates cJSON objs for innermost "data" data structure and subject type
			cJSON *inner_data = cJSON_GetObjectItemCaseSensitive(item, "data");
			cJSON *subject_type = NULL;

			if (inner_data != NULL){
				subject_type = cJSON_GetObjectItemCaseSensitive(inner_data, "subject_type");
			}

			//if subject type exists, creates card of appropriate type at deck location idx; otherwise handles error and returns early
			if (subject_type != NULL && cJSON_IsString(subject_type)){
				(deck -> cards)[idx] = card_init(subject_type -> valuestring);
			}
			else {
				fprintf(stderr, "ERROR: Failed to parse JSON file: key 'subject_type' is either not present or corresponds to an unexpected value.\n");
				deck_del(deck);
				deck = NULL;
				break;
			}

			//free memory and increment idx
			if (subject_type != NULL){
				cJSON_Delete(subject_type);
			}
			cJSON_Delete(inner_data);
			idx++;
		}

		//free memory and return
		cJSON_Delete(item);
		return deck;
	}
	else {
		//error handling
		fprintf(stderr, "ERROR: Failed to parse JSON file: key 'total_count' is either not present or corresponds to an unexpected value.\n");
		return NULL;
	}
}

/**
 * traverses the provided cJSON dataset. assumes it follows the structures shown in WaniKani's API documentation
 * @param deck the study deck the parsed data is to be entered into
 * @param data the dataset to traverse - must conform to either the assignment or subject data structure specifications
 * @return int 0 if the operation was carried out successfully, 1 otherwise
 */
int data_traverse(Deck *deck, cJSON *data){
	//init deck traversal idx var, cJSON data traversal var, exit status var
	int idx = 0;
	int output = 1;
	cJSON *entry = NULL;

	//null guard
	if (deck != NULL && data != NULL){
		//traverse
		cJSON_ArrayForEach(entry, data){
			//init cJSON objs for "data" data structure, individual item in the array
			cJSON *array = cJSON_GetObjectItemCaseSensitive(entry, "data");
			cJSON *item;

			//traverse, but again
			cJSON_ArrayForEach(item, array){
				//define pointer to current card, key, and to appropriate card member, for convenience
				Card *card = (deck -> cards)[idx];
				char *key = item -> string;
				void *ptr = card_member(card, key);

				//ensures ptr is valid, then checks the item type, casting ptr to appropriate data type, allocating memory, and copying data into it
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
						//determines arr size
						int arr_size = cJSON_GetArraySize(item);
					
						//handles the five cases established by the wanikani api spec; first four are data structures, last is just an array of strings
						//for first four: record parsed meaning objs to the cast data structure, then alloc memory, record int size value
						//fifth is special; see below
						if (!strcmp(key, "meanings")){
							Meaning ***meanings_ptr = (Meaning ***) ptr;
							*meanings_ptr = parse_meanings(item);
							card -> meanings_size = calloc(1, sizeof(int));
							*(card -> meanings_size) = arr_size;
						}
						else if (!strcmp(key, "auxiliary_meanings")){
							Auxiliary_Meaning ***aux_ptr = (Auxiliary_Meaning ***) ptr;
							*aux_ptr = parse_auxs(item);
							card -> auxiliary_meanings_size = calloc(1, sizeof(int));
							*(card -> auxiliary_meanings_size) = arr_size;
						}
						else if (!strcmp(key, "readings")){
							Reading ***reading_ptr = (Reading ***) ptr;
							*reading_ptr = parse_readings(item);
							int *read_size_ptr = card_member(card, "readings_size");
							read_size_ptr = calloc(1, sizeof(int));
							*(read_size_ptr) = arr_size;
						}
						else if (!strcmp(key, "context_sentences")){
							Context_Sentence ***context_ptr = (Context_Sentence ***) ptr;
							*context_ptr = parse_contexts(item);
							int *context_size_ptr = card_member(card, "context_sentences_size");
							context_size_ptr = calloc(1, sizeof(int));
							*(context_size_ptr) = arr_size;
						}
						else if (!strcmp(key, "parts_of_speech")){
							//casts ptr, defines index for traversing parts_of_speech char**
							char **parts_ptr = (char **) ptr;
							int arr_idx = 0;
							
							//allocs memory parts_ptr
							parts_ptr = calloc(cJSON_GetArraySize(item), sizeof(char *));
							for (int i=0; i<cJSON_GetArraySize(item); i++){
								parts_ptr[i] = calloc(PART_SPEECH_SIZE, sizeof(char));
							}
					
							//defines cJSON var for storing each part of speech as the arr is traversed
							cJSON *part;

							//traverse
							cJSON_ArrayForEach(part, item){
								//creates pointer to current string target location for convenience
								char *current_str = parts_ptr[arr_idx];
								
								//if cJSON part is a valid string, copy into target and increment index
								if (part != NULL && cJSON_IsString(part)){
									strcpy(current_str, part -> valuestring);
									idx++;
								}
							}
							
							//record size of array to card
							int *parts_size_ptr = card_member(card, "parts_of_speech_size");
							parts_size_ptr = calloc(1, sizeof(int));
							*(parts_size_ptr) = arr_size;
							cJSON_Delete(part);
						}
					}	
				}
			}
			//free memory and increment idx
			cJSON_Delete(item);
			cJSON_Delete(array);
			idx++;
		}
		output = 0;
	}
	//free memory and return
	cJSON_Delete(entry);
	return output;
}

/**
 * builds a study deck from the information contained in aptr and sptr
 * @param aptr pointer to the json file containing assignment information
 * @param sptr pointer to the json file containing subject information
 * @return Card** a deck of cards to study, or NULL if failed
 */
Deck* build_deck(FILE *aptr, FILE *sptr){
	//declare output var
	Deck *deck = NULL;

	//null guard
	if (aptr != NULL && sptr != NULL){
		//find the size of each file, create buffer of appropriate size
		long int a_size = file_size(aptr);
		long int s_size = file_size(sptr);
		char *a_buffer = calloc(a_size + 1, sizeof(char));
		char *s_buffer = calloc(s_size + 1, sizeof(char));

		//if buffer is of incorrect size, free memory and return early
		if (fread(a_buffer, sizeof(char), a_size / sizeof(char), aptr) != ((a_size + 1) * sizeof(char) - 1) || 
			fread(s_buffer, sizeof(char), s_size / sizeof(char), sptr) != ((s_size + 1) * sizeof(char) - 1)){
			free(a_buffer);
			free(s_buffer);
			return NULL;
		}

		//null terminate both buffers
		a_buffer[a_size] = '\0';
		s_buffer[s_size] = '\0';

		//begins cJSON parsing procedure
		cJSON *a_json = cJSON_Parse(a_buffer);	
		cJSON *s_json = cJSON_Parse(s_buffer);

		//handle errors
		if (a_json == NULL || s_json == NULL){
			const char *err_ptr = cJSON_GetErrorPtr();
			if (err_ptr != NULL) {
				printf("JSON parse error %s\n", err_ptr);
			}
		}
		else {
			//initialize deck to skeleton
			deck = deck_skeleton(a_json);

			//initializing json traversal vars, deck var
			cJSON *a_data = cJSON_GetObjectItemCaseSensitive(a_json, "data");
			cJSON *s_data = cJSON_GetObjectItemCaseSensitive(s_json, "data");
			
			//traversing assignment/subject json structures, putting information into each respective card
			if (data_traverse(deck, a_data) + data_traverse(deck, s_data) != 0){
				deck_del(deck);
				deck = NULL;
			}

			//free memory
			cJSON_Delete(a_data);
			cJSON_Delete(s_data);
		}
		//free memory
		cJSON_Delete(a_json);
		cJSON_Delete(s_json);
		free(a_buffer);
		free(s_buffer);
	}
	return deck;
}
