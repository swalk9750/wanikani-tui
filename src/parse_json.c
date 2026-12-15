#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <cjson/cJSON.h>
#include "file_ops.h"
#include "struct_ops.h"

#define STR_ID_SIZE 8

/**
 * finds the number of entries returned by a wanikani api call
 * @param jptr pointer to the json file created by the api call
 * @return int number of entries in the file, or zero if the file couldn't be parsed
 */
int get_size(FILE *jptr){
	long int size = file_size(jptr);
	char *buffer = calloc(size + 1, sizeof(char));
	if (fread(buffer, sizeof(char), size / sizeof(char), jptr) != ((size + 1) * sizeof(char) - 1)){
		return 0;
	}
	
	buffer[size] = '\0';
	cJSON *json = cJSON_Parse(buffer);
	if (json != NULL){
		cJSON *total_count = cJSON_GetObjectItemCaseSensitive(json, "total_count");
		if (cJSON_IsNumber(total_count)){
			return(total_count -> valueint);
		}
		else {
			if (total_count != NULL){
				printf("literally anything\n");
				printf("%s\n", total_count -> valuestring);
			}
			return 0;
		}
	}
	else {
		return 0;
	}
}

/**
 * examines the json data provided by a wanikani api call to find the unique identifiers for each entry
 * @param jptr pointer to the json file created by the api call
 * @return char** list id numbers parsed as strings
 */
char** get_subjects_by_id(FILE *jptr){
	long int size = file_size(jptr);
	char *buffer = calloc(size + 1, sizeof(char));
	if (fread(buffer, sizeof(char), size / sizeof(char), jptr) != ((size + 1) * sizeof(char) - 1)){
		return NULL;
	}
	buffer[size] = '\0';
	cJSON *json = cJSON_Parse(buffer);	

	if (json == NULL){
		const char *err_ptr = cJSON_GetErrorPtr();
		if (err_ptr != NULL) {
			printf("JSON parse error %s\n", err_ptr);
		}
		cJSON_Delete(json);
		return NULL;
	}
	else {
		cJSON *data = cJSON_GetObjectItemCaseSensitive(json, "data");
		int cards = get_size(jptr);
		int idx = 0;
		cJSON *assignment;
		char **arr = calloc(cards, sizeof(char*));
		cJSON_ArrayForEach(assignment, data){
			cJSON *subject_data = cJSON_GetObjectItemCaseSensitive(assignment, "data");
			cJSON *subject_id = cJSON_GetObjectItemCaseSensitive(subject_data, "subject_id");
			arr[idx] = calloc(STR_ID_SIZE, sizeof(char));
			sprintf(arr[idx++], "%d", subject_id -> valueint);
		}
		return arr;
	}
}

/**
 * returns an array of structs representing the meanings listed in the provided JSON array
 * @param array JSON array with key meanings congruent to WaniKani API specification
 * @return Meaning** an array of pointers to Meaning structs
 */
Meaning** parse_meanings(cJSON *array){
	if (cJSON_IsArray(array)){
		int idx = 0;
		int size = cJSON_GetArraySize(array);
		cJSON *entry;
		Meaning **meanings = calloc(size, sizeof(Meaning *));

		cJSON_ArrayForEach(entry, array){
			meanings[idx] = meaning_init();
			cJSON *meaning = cJSON_GetObjectItemCaseSensitive(entry, "meaning");
			cJSON *primary = cJSON_GetObjectItemCaseSensitive(entry, "primary");
			cJSON *accepted_answer = cJSON_GetObjectItemCaseSensitive(entry, "accepted_answer");

			if (meaning != NULL && cJSON_IsString(meaning)){
				meanings[idx] -> meaning = calloc(strlen(meaning -> valuestring), sizeof(char));
				strcpy(meanings[idx] -> meaning, meaning -> valuestring);
			}
			if (primary != NULL && cJSON_IsBool(primary)){
				meanings[idx] -> primary = calloc(1, sizeof(int));
				*(meanings[idx] -> primary) = cJSON_IsTrue(primary) ? 1 : 0;
			}
			if (accepted_answer != NULL && cJSON_IsBool(accepted_answer)){
				meanings[idx] -> accepted_answer = calloc(1, sizeof(int));
				*(meanings[idx] -> accepted_answer) = cJSON_IsTrue(accepted_answer) ? 1 : 0;
			}

			cJSON_Delete(meaning);
			cJSON_Delete(primary);
			cJSON_Delete(accepted_answer);
			idx++;
		}
		cJSON_Delete(entry);
		return meanings;
	}
	else {
		fprintf(stderr, "Failed to parse JSON file: key 'meanings' is not present, contains unexpected values, or is not an array\n");
		return NULL;
	}
}

/**
 * returns an array of structs representing the auxiliary meanings listed in the provided JSON array
 * @param array JSON array with key meanings congruent to WaniKani API specification
 * @return Auxiliary_Meaning** list of pointers to Auxiliary_Meaning structs
 */
Auxiliary_Meaning** parse_auxs(cJSON *array){
	if (cJSON_IsArray(array)){
		int idx = 0;
		int size = cJSON_GetArraySize(array);
		cJSON *entry;
		Auxiliary_Meaning **auxs = calloc(size, sizeof(Auxiliary_Meaning *));

		cJSON_ArrayForEach(entry, array){
			auxs[idx] = aux_init();
			cJSON *meaning = cJSON_GetObjectItemCaseSensitive(entry, "meaning");
			cJSON *type = cJSON_GetObjectItemCaseSensitive(entry, "type");

			if (meaning != NULL && cJSON_IsString(meaning)){
				auxs[idx] -> meaning = calloc(strlen(meaning -> valuestring), sizeof(char));
				strcpy(auxs[idx] -> meaning, meaning -> valuestring);
			}
			if (type != NULL && cJSON_IsString(type)){
				auxs[idx] -> type = calloc(strlen(type -> valuestring), sizeof(char));
				strcpy(auxs[idx] -> type, type -> valuestring);
			}

			cJSON_Delete(meaning);
			cJSON_Delete(type);
			idx++;
		}
		cJSON_Delete(entry);
		return auxs;
	}
	else {
		fprintf(stderr, "Failed to parse JSON file: key auxiliary_meanings is not present, contains unexpected values, or is not an array\n");
		return NULL;
	}
}

/**
 * returns an array of structs representing the readings listed in the provided JSON array
 * @param array JSON array with key meanings congruent to WaniKani API specification
 * @return Reading** list of pointers to Reading structs
 */
Reading** parse_readings(cJSON *array){
	if (cJSON_IsArray(array)){
		int idx = 0;
		int size = cJSON_GetArraySize(array);
		cJSON *entry;
		Reading **readings = calloc(size, sizeof(Reading *));

		cJSON_ArrayForEach(entry, array){
			readings[idx] = reading_init();
			cJSON *reading = cJSON_GetObjectItemCaseSensitive(entry, "reading");
			cJSON *primary = cJSON_GetObjectItemCaseSensitive(entry, "primary");
			cJSON *accepted_answer = cJSON_GetObjectItemCaseSensitive(entry, "accepted_answer");
			cJSON *type = cJSON_GetObjectItemCaseSensitive(entry, "type");

			if (reading != NULL && cJSON_IsString(reading)){
				readings[idx] -> reading = calloc(strlen(reading -> valuestring), sizeof(char));
				strcpy(readings[idx] -> reading, reading -> valuestring);
			}
			if (primary != NULL && cJSON_IsBool(primary)){
				readings[idx] -> primary = calloc(1, sizeof(int));
				*(readings[idx] -> primary) = cJSON_IsTrue(primary) ? 1 : 0;
			}
			if (accepted_answer != NULL && cJSON_IsBool(accepted_answer)){
				readings[idx] -> accepted_answer = calloc(1, sizeof(int));
				*(readings[idx] -> accepted_answer) = cJSON_IsTrue(accepted_answer) ? 1 : 0;
			}
			if (type != NULL && cJSON_IsString(type)){
				readings[idx] -> type = calloc(strlen(type -> valuestring), sizeof(char));
				strcpy(readings[idx] -> type, type -> valuestring);
			}

			cJSON_Delete(reading);
			cJSON_Delete(primary);
			cJSON_Delete(accepted_answer);
			cJSON_Delete(type);
			idx++;
		}
		cJSON_Delete(entry);
		return readings;
	}
	else {
		fprintf(stderr, "Failed to parse JSON file: key 'readings' is not present, contains unexpected values, or is not an array\n");
		return NULL;
	}
}

/**
 * returns an array of structs representing the context sentences listed in the provided JSON array
 * @param array JSON array with key meanings congruent to WaniKani API specification
 * @return Reading** list of pointers to Context_Sentence structs
 */
Context_Sentence** parse_contexts(cJSON *array){
	if (cJSON_IsArray(array)){
		int idx = 0;
		int size = cJSON_GetArraySize(array);
		cJSON *entry;
		Context_Sentence **contexts = calloc(size, sizeof(Context_Sentence *));
	
		cJSON_ArrayForEach(entry, array){
			contexts[idx] = context_init();
			cJSON *en = cJSON_GetObjectItemCaseSensitive(entry, "en");
			cJSON *ja = cJSON_GetObjectItemCaseSensitive(entry, "ja");

			if (en != NULL && cJSON_IsString(en)){
				contexts[idx] -> en = calloc(strlen(en -> valuestring), sizeof(char));
				strcpy(contexts[idx] -> en, en -> valuestring);
			}
			if (ja != NULL && cJSON_IsString(ja)){
				contexts[idx] -> ja = calloc(strlen(ja -> valuestring), sizeof(char));
				strcpy(contexts[idx] -> ja, ja -> valuestring);
			}

			cJSON_Delete(en);
			cJSON_Delete(ja);
			idx++;
		}
		cJSON_Delete(entry);
		return contexts;
	}
	else {
		fprintf(stderr, "Failed to parse JSON file: key 'context_sentences' is not present, contains unexpected values, or is not an array\n");
		return NULL;
	}
}
