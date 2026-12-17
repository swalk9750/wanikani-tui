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
		}
		//free cJSON objs
		cJSON_Delete(assignment);
	}

	//free memory and return
	free(buffer);
	return output;
}


