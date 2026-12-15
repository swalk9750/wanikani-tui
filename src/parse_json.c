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
 * @return int number of entries in the file, or negative one if the file couldn't be parsed
 */
int get_size(FILE *jptr){
	//define output, size, and file buffer vars, init memory for buffer
	int output = -1;
	long int size = file_size(jptr);
	char *buffer = calloc(size + 1, sizeof(char));

	//read file contents into buffer, returns early if failure
	if (fread(buffer, sizeof(char), size / sizeof(char), jptr) != ((size + 1) * sizeof(char) - 1)){
		free(buffer);
		return 0;
	}

	//null-terminates
	buffer[size] = '\0';

	//json parse routine
	cJSON *json = cJSON_Parse(buffer);
	if (json != NULL){
		//find total_count in json data (specified in wanikani api), check if int. if so, return that value
		cJSON *total_count = cJSON_GetObjectItemCaseSensitive(json, "total_count");
		if (cJSON_IsNumber(total_count)){
			output = total_count -> valueint;
		}
		cJSON_Delete(total_count);
	}

	//TODO: add error handling
	//free memory and return
	cJSON_Delete(json);
	free(buffer);
	return output;
}

/**
 * examines the json data provided by a wanikani api call to find the unique identifiers for each entry
 * @param jptr pointer to the json file created by the api call
 * @return char** list id numbers parsed as strings, or NULL if parse failure
 */
char** get_subjects_by_id(FILE *jptr){
	//define output, size vars; init buffer memory
	char **output = NULL;
	long int size = file_size(jptr);
	char *buffer = calloc(size + 1, sizeof(char));

	//read file contents into buffer, return early if failure
	if (fread(buffer, sizeof(char), size / sizeof(char), jptr) != ((size + 1) * sizeof(char) - 1)){
		free(buffer);
		return NULL;
	}

	//null terminate
	buffer[size] = '\0';

	//begin json parse routine
	cJSON *json = cJSON_Parse(buffer);
	if (json == NULL){
		//error handlnig
		const char *err_ptr = cJSON_GetErrorPtr();
		if (err_ptr != NULL) {
			printf("JSON parse error %s\n", err_ptr);
		}
	}
	else {
		//as per wanikani api spec, "data" array contains the subject ids; init cJSON vars and traverse
		cJSON *data = cJSON_GetObjectItemCaseSensitive(json, "data");
		cJSON *assignment;

		//define index for traversal of output arr, init memory for output arr 
		int idx = 0;
		output = calloc(get_size(jptr), sizeof(char*));

		//traverse cJSON array
		cJSON_ArrayForEach(assignment, data){
			//init cJSON vars for wanikani api spec nested data structure
			cJSON *subject_data = cJSON_GetObjectItemCaseSensitive(assignment, "data");
			cJSON *subject_id = cJSON_GetObjectItemCaseSensitive(subject_data, "subject_id");
			
			//init memory for id, copy id into output
			output[idx] = calloc(STR_ID_SIZE, sizeof(char));
			sprintf(output[idx++], "%d", subject_id -> valueint);

			//free cJSON objs
			cJSON_Delete(subject_id);
			cJSON_Delete(subject_data);
		}
		//free cJSON objs
		cJSON_Delete(assignment);
		cJSON_Delete(data);
	}

	//free memory and return
	cJSON_Delete(json);
	free(buffer);
	return output;
}

/**
 * returns an array of structs representing the meanings listed in the provided JSON array
 * @param array JSON array with key meanings congruent to WaniKani API specification
 * @return Meaning** an array of pointers to Meaning structs
 */
Meaning** parse_meanings(cJSON *array){
	//traverse passed var if it is indeed an array
	if (array != NULL && cJSON_IsArray(array)){
		//init idx for traversing output arr, memory for output arr
		int idx = 0;
		Meaning **meanings = calloc(cJSON_GetArraySize(array), sizeof(Meaning *));

		//define entry var for the cJSON_ArrayForEach func to load data into
		cJSON *entry;

		//traverse
		cJSON_ArrayForEach(entry, array){
			//init memory for meaning obj in arr location idx
			meanings[idx] = meaning_init();

			//according to wanikani api spec, obj of type meaning will never have more than these three values
			cJSON *meaning = cJSON_GetObjectItemCaseSensitive(entry, "meaning");
			cJSON *primary = cJSON_GetObjectItemCaseSensitive(entry, "primary");
			cJSON *accepted_answer = cJSON_GetObjectItemCaseSensitive(entry, "accepted_answer");

			//checks if each value is present, and if so, determines if they are of the correct data type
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

			//free memory and incremement idx
			cJSON_Delete(meaning);
			cJSON_Delete(primary);
			cJSON_Delete(accepted_answer);
			idx++;
		}
		//free memory and return
		cJSON_Delete(entry);
		return meanings;
	}
	else {
		//handles errors and returns NULL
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
	//traverse passed var if it is indeed an array
	if (array != NULL && cJSON_IsArray(array)){
		//init idx for traversing output arr, memory for output arr
		int idx = 0;
		Auxiliary_Meaning **auxs = calloc(cJSON_GetArraySize(array), sizeof(Auxiliary_Meaning *));

		//define entry var for the cJSON_ArrayForEach func to load data into
		cJSON *entry;

		//traverse
		cJSON_ArrayForEach(entry, array){
			//init memory for aux meaning obj in arr location idx
			auxs[idx] = aux_init();

			//wanikani api spec says only these two values are valid for aux meaning data structure
			cJSON *meaning = cJSON_GetObjectItemCaseSensitive(entry, "meaning");
			cJSON *type = cJSON_GetObjectItemCaseSensitive(entry, "type");

			//checks if values are present and if they are of the correct data type
			if (meaning != NULL && cJSON_IsString(meaning)){
				auxs[idx] -> meaning = calloc(strlen(meaning -> valuestring), sizeof(char));
				strcpy(auxs[idx] -> meaning, meaning -> valuestring);
			}
			if (type != NULL && cJSON_IsString(type)){
				auxs[idx] -> type = calloc(strlen(type -> valuestring), sizeof(char));
				strcpy(auxs[idx] -> type, type -> valuestring);
			}

			//free memory and increment idx
			cJSON_Delete(meaning);
			cJSON_Delete(type);
			idx++;
		}
		//free memory and return
		cJSON_Delete(entry);
		return auxs;
	}
	else {
		//handles errors and returns NULL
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
	//traverse passed arr if it is indeed an array
	if (array != NULL && cJSON_IsArray(array)){
		//init idx for traversing output arr, memory for output arr
		int idx = 0;
		Reading **readings = calloc(cJSON_GetArraySize(array), sizeof(Reading *));

		//define entry var for the cJSON_ArrayForEach func to load data into
		cJSON *entry;

		//traverse
		cJSON_ArrayForEach(entry, array){
			//init memory for reading obj in arr location idx
			readings[idx] = reading_init();

			//wanikani api spec says only these four values are valid for reading data structures
			cJSON *reading = cJSON_GetObjectItemCaseSensitive(entry, "reading");
			cJSON *primary = cJSON_GetObjectItemCaseSensitive(entry, "primary");
			cJSON *accepted_answer = cJSON_GetObjectItemCaseSensitive(entry, "accepted_answer");
			cJSON *type = cJSON_GetObjectItemCaseSensitive(entry, "type");

			//checks if values are present, and if so, if they are of the correct data type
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

			//free memory and increment idx
			cJSON_Delete(reading);
			cJSON_Delete(primary);
			cJSON_Delete(accepted_answer);
			cJSON_Delete(type);
			idx++;
		}
		//free memory and return
		cJSON_Delete(entry);
		return readings;
	}
	else {
		//handles errors and returns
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
	//traverses passed arr if it is indeed an array
	if (array != NULL && cJSON_IsArray(array)){
		//init idx for traversing output arr, memory for output arr
		int idx = 0;
		Context_Sentence **contexts = calloc(cJSON_GetArraySize(array), sizeof(Context_Sentence *));

		//define entry var for the cJSON_ArrayForEach func to load data into
		cJSON *entry;

		//traverse
		cJSON_ArrayForEach(entry, array){
			//init memory for context sentence obj in arr location idx
			contexts[idx] = context_init();
			
			//wanikani api spec says context sentences will only be in english and japanese and contain no other data
			cJSON *en = cJSON_GetObjectItemCaseSensitive(entry, "en");
			cJSON *ja = cJSON_GetObjectItemCaseSensitive(entry, "ja");

			//checks if sentences are present in english or japanese or both, and if they are encoded as strings
			if (en != NULL && cJSON_IsString(en)){
				contexts[idx] -> en = calloc(strlen(en -> valuestring), sizeof(char));
				strcpy(contexts[idx] -> en, en -> valuestring);
			}
			if (ja != NULL && cJSON_IsString(ja)){
				contexts[idx] -> ja = calloc(strlen(ja -> valuestring), sizeof(char));
				strcpy(contexts[idx] -> ja, ja -> valuestring);
			}

			//free memory and increment idx
			cJSON_Delete(en);
			cJSON_Delete(ja);
			idx++;
		}
		//free memory and return
		cJSON_Delete(entry);
		return contexts;
	}
	else {
		//handles errors and returns NULL
		fprintf(stderr, "Failed to parse JSON file: key 'context_sentences' is not present, contains unexpected values, or is not an array\n");
		return NULL;
	}
}
