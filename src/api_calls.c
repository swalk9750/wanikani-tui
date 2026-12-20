/**
 * @file api_calls.c
 * @brief makes wanikani api calls and writes the results to specified files
 *
 * @author Samantha Walk <sw7640@proton.me>
 */
#include <stdio.h>
#include <stdlib.h>
#include <curl/curl.h>
#include <string.h>
#include "parse_json.h"
#include "struct_ops.h"
#include "constants.h"

/**
 * retrieves wanikani api token from requesite file token.txt
 * @return char* api token represented as a string, or NULL if failed to acquire token
 */
char* fetch_token(void){
	//init memory for token str, open file, init var for determining if the token was found
	char *token = calloc(BUFFER_SMALL, sizeof(char));
	FILE *fptr = fopen("cache/token.txt", "r");
	int success = 0;

	//check to see if the file was opened, then read contents into token buffer
	if (fptr != NULL){
		success = fread(token, sizeof(char), BUFFER_SMALL, fptr); 
	}

	//close token.txt
	fclose(fptr);

	//return buffer if successful, otherwise return NULL
	if (success){
		return token;
	}
	else {
		return NULL;
	}
}

/**
 * writes review/lesson information to the file specified
 * @param ptr data to be written
 * @param size size of each unit of data
 * @param nmemb number of data units
 * @param userdata pointer to file
 * @return size_t number of bytes written
 */
size_t write_callback(char *ptr, size_t size, size_t nmemb, void *userdata){
	return fwrite(ptr, size, nmemb, userdata);
}

/**
 * makes an api request to wanikani of specified type
 * @param fptr pointer to the file the data is to be written to
 * @param link api call url
 * @return int 0 if api call was successful, 1 if not
 */
int api_request(FILE *fptr, char *link){
	//fetch token from token.txt, define output var
	char *token = fetch_token();
	int output = 1;

	//init curl vars for making api request
	CURL *curl;
	CURLcode err;
	curl_global_init(CURL_GLOBAL_DEFAULT);
	curl = curl_easy_init();

	//null guard
	if (curl != NULL){
		//in order of appearance: (1) sets curl to make an HTTP request to the provided link; (2) uses HTTPS token bearer authentication method; (3) provides the token;
		//(4) tells curl what to do with the received information; & (5) provides a pointer for it to write to
		curl_easy_setopt(curl, CURLOPT_URL, link);
		curl_easy_setopt(curl, CURLOPT_HTTPAUTH, CURLAUTH_BEARER);
		curl_easy_setopt(curl, CURLOPT_XOAUTH2_BEARER, token);
		curl_easy_setopt(curl, CURLOPT_WRITEFUNCTION, write_callback);
		curl_easy_setopt(curl, CURLOPT_WRITEDATA, fptr);

		//performs the curl operation, return error if failure, change output to success otherwise
		err = curl_easy_perform(curl);
		if (err != CURLE_OK){
			//TODO: proper error logging
			//fprintf(stderr, "curl_easy_perform() failed: %s\n", curl_easy_strerror(err));
		}
		else {
			output = 0;
		}

		//free memory
		curl_easy_cleanup(curl);
	}

	//free memory and return
	curl_global_cleanup();
	free(token);
	return output;
}

/**
 * makes an api request to wanikani for card data
 * @param jptr JSON file from which card ids are to be gleaned
 * @param sptr JSON file to which 
 * @return int 0 if api call was successful, 1 if not
 */
int call_subjects(FILE *jptr, FILE *sptr){
	//init id storage, success verification vars
	char **ids = get_subjects_by_id(jptr);
	int success = 1;

	//null guard
	if (jptr != NULL && sptr != NULL && ids != NULL){
		//checks the number of entries, then makes an api request of n=500 if the number is greater than the maximum, or the number itself if it is not
		int size = get_size(jptr);
		int limit = size > DECK_MAX_SIZE ? DECK_MAX_SIZE : size;

		//allocates a buffer to write the URL as a string, initializes it to the api call format
		char *url = calloc(BUFFER_LARGE, sizeof(char));
		strcat(url, "https://api.wanikani.com/v2/subjects?ids=");

		//traverses the array of ids, appending to the buffer as it goes and freeing the memory for each, then removes extraneous comma
		for (int i=0; i<limit; i++){
			//null guard (should never trigger, but, yk)
			if (ids[i] != NULL){
				strcat(url, ids[i]);
				strcat(url, ",");
				free(ids[i]);
			}
		}

		//null terminates
		url[strlen(url) - 1] = '\0';

		//makes the api call
		success = api_request(sptr, url);
		free(url);
	}
	//free memory and return
	free(ids);
	return success;
}

/**
 * makes an api request to wanikani for all available reviews
 * @return int 0 if api call was successful, 1 if not
 */
int call_reviews(void){
	FILE *jptr = fopen("cache/review.json", "wb+");
	FILE *sptr = fopen("cache/review-cards.json", "wb+");
	if (jptr == NULL || sptr == NULL){
		//fprintf(stderr, "Review .json files could not be opened.\n");
		return 1;
	}
	else {
		int success = 0;
		success = api_request(jptr, "https://api.wanikani.com/v2/assignments?immediately_available_for_review");
		//fprintf(stderr, !success ? "review data available in review.json\n" : "failed to write review data\n");
		fclose(jptr);
		jptr = fopen("cache/review.json", "rb");
		call_subjects(jptr, sptr);
		fclose(jptr);
		fclose(sptr);
		return success;
	}
}

/**
 * makes an api request to wanikani for all available lessons
 * @return int 0 if api call was successful, 1 if not
 */
int call_lessons(void){
	FILE *jptr = fopen("cache/lesson.json", "wb+");
	FILE *sptr = fopen("cache/lesson-cards.json", "wb+");
	if (jptr == NULL || sptr == NULL){
		//fprintf(stderr, "Lesson .json files could not be opened\n");
		return 1;
	}
	else {
		int success = 0;
		success = api_request(jptr, "https://api.wanikani.com/v2/assignments?immediately_available_for_lessons");
		//fprintf(stderr, !success ? "lesson data available in lesson.json\n" : "failed to write lesson data\n");
		fclose(jptr);
		jptr = fopen("cache/review.json", "rb");
		call_subjects(jptr, sptr);
		fclose(jptr);
		fclose(sptr);
		return success;
	}
}
