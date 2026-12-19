/**
 * @file parse_json.c
 * @brief functions useful for parsing WaniKani api-compliant JSON files into structures useable by this program
 *
 * @author Samantha Walk <sw7640@proton.me>
 */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <cjson/cJSON.h>
#include "file_ops.h"
#include "struct_ops.h"
#include "build_deck.h"
#include "parse_json.h"
#include "constants.h"

/**
 * handles initialization of cJSON objects
 * @param jptr pointer to the JSON file to be parsed
 * @return cJSON* pointer to a cJSON object, or NULL if failure
 */
cJSON* parse(FILE *jptr){
	if (jptr != NULL){
		//allocate buffer memory
		long int size = file_size(jptr);
		char *buffer = calloc(size + 1, sizeof(char));
		
		//reads file contents into buffer, frees memory and returns early if failure
		if (fread(buffer, sizeof(char), size / sizeof(char), jptr) == size * sizeof(char)){
			//null terminates for cJSON parser, then parses
			buffer[size] = '\0';
			cJSON *out = cJSON_Parse(buffer);
			
			//error checking
			if (out != NULL){
				return out;
			}
			else {
				const char *err_ptr = cJSON_GetErrorPtr();
				if (err_ptr != NULL){
					printf("JSON parse error %s\n", err_ptr);
				}
			}
		}
		else {
			free(buffer);
		}
	}
	return NULL;
}

/**
 * creates and returns an array of uint16_t integers from the array corresponding to the provided key in the provided dataset
 * @param data the cJSON object containing the array
 * @param key the key corresponding to an array within the above dataset
 */
uint16_t* get_ids(cJSON *data, char *key){
	if (data != NULL && key != NULL){
		cJSON *arr = cJSON_GetObjectItemCaseSensitive(data, key);
		if (arr != NULL && cJSON_IsArray(arr)){
			uint16_t *output = calloc(cJSON_GetArraySize(arr), sizeof(uint16_t));
			cJSON *item;
			uint8_t idx = 0;
			cJSON_ArrayForEach(item, arr){
				if (item != NULL && cJSON_IsNumber(item)){
					output[idx++] = (uint16_t) item -> valueint;
				}
			}
			return output;
		}
	}
	return NULL;
}

/**
 * gets the string corresponding to the provided key from the provided dataset, and returns a pointer to it
 * @param data the dataset to be examined
 * @param key the key to be found in the dataset
 * @return char* the corresponding string, or NULL if it is not present
 */
char* get_string(cJSON *data, char *key){
	if (data != NULL && key != NULL){
		cJSON *string = cJSON_GetObjectItemCaseSensitive(data, key);
		if (string != NULL && cJSON_IsString(string)){
			char *str = string -> valuestring;
			char *output = calloc(strlen(str), sizeof(char));
			strcpy(output, str);
			return output;
		}
	}
	return NULL;
}

/**
 * creates and returns an array of strings from the parts_of_speech array in the provided dataset
 * @param data the dataset to be searched
 */
char** get_parts_of_speech(cJSON *data){
	if (data != NULL){
		cJSON *arr = cJSON_GetObjectItemCaseSensitive(data, "parts_of_speech");
		if (arr != NULL && cJSON_IsArray(arr)){
			char **output = calloc(cJSON_GetArraySize(arr), sizeof(char *));
			uint8_t idx = 0;
			cJSON *item;
			cJSON_ArrayForEach(item, arr){
				if (item != NULL && cJSON_IsString(item)){
					char *str = item -> valuestring;
					output[idx] = calloc(strlen(str), sizeof(char));
					strcpy(output[idx++], str);
				}
			}
			return output;
		}
	}
	return NULL;
}

/**
 * creates and returns a list of Reading objects from the provided dataset
 * @param data the dataset to be evaluated
 * @return Reading* list of readings
 */
Reading* get_readings(cJSON *data){
	if (data != NULL){
		cJSON *readings = cJSON_GetObjectItemCaseSensitive(data, "readings");
		if (readings != NULL && cJSON_IsArray(readings)){
			Reading *arr = calloc(cJSON_GetArraySize(readings), sizeof(Reading));
			uint8_t idx = 0;
			cJSON *reading;
			cJSON_ArrayForEach(reading, readings){
				char *str = get_string(reading, "reading");
				if (str != NULL){
					arr[idx].reading = str;
				}
				cJSON *accepted = cJSON_GetObjectItemCaseSensitive(data, "accepted");
				cJSON *primary = cJSON_GetObjectItemCaseSensitive(data, "primary");
				cJSON *type = cJSON_GetObjectItemCaseSensitive(data, "type");
				if (accepted != NULL && cJSON_IsBool(accepted)){
					arr[idx].accepted = cJSON_IsTrue(accepted);
				}
				if (primary != NULL && cJSON_IsBool(primary)){
					arr[idx].main = cJSON_IsTrue(primary);
				}
				if (type != NULL && cJSON_IsString(type)){
					char *typestr = type -> valuestring;
					if (!strcmp(typestr, "onyomi")){
						arr[idx].type = ONYOMI;
					}
					else if (!strcmp(typestr, "kunyomi")){
						arr[idx].type = KUNYOMI;
					}
					else if (!strcmp(typestr, "nanori")){
						arr[idx].type = NANORI;
					}
				}
				idx++;
			}
			return arr;
		}
	}
	return NULL;
}

/**
 * creates and returns a list of Sentence objects from the provided dataset
 * @param data the dataset to be evaluated
 * @return Sentence* list of context sentences
 */
Sentence* get_sentences(cJSON *data){
	if (data != NULL){
		cJSON *sentences = cJSON_GetObjectItemCaseSensitive(data, "context_sentences");
		if (sentences != NULL && cJSON_IsArray(sentences)){
			uint8_t idx = 0;
			Sentence *arr = calloc(cJSON_GetArraySize(sentences), sizeof(Sentence));
			cJSON *sentence;
			cJSON_ArrayForEach(sentence, sentences){
				if (sentence != NULL){
					char *ja = get_string(data, "ja");
					char *en = get_string(data, "en");
					if (ja != NULL){
						arr[idx].ja = ja;
					}
					if (en != NULL){
						arr[idx].en = en;
					}
				}
				idx++;
			}
			return arr;
		}
	}
	return NULL;
}

/**
 * finds the number of entries returned by a wanikani api call
 * @param jptr pointer to the json file created by the api call
 * @return uint16_t number of entries in the file, or UINT16_MAX if the file couldn't be parsed
 */
uint16_t get_size(FILE *jptr){
	//define output, cJSON object vars
	uint16_t output = UINT16_MAX;
	cJSON *json = parse(jptr);

	if (json != NULL){
		//find total_count in json data (specified in wanikani api), check if int. if so, return that value
		cJSON *total_count = cJSON_GetObjectItemCaseSensitive(json, "total_count");
		if (cJSON_IsNumber(total_count)){
			output = (uint16_t) total_count -> valueint;
		}
		cJSON_Delete(total_count);
	}

	cJSON_Delete(json);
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
	cJSON *json = parse(jptr);

	if (json != NULL){
		//as per wanikani api spec, "data" array contains the subject ids; init cJSON vars and traverse
		cJSON *data = cJSON_GetObjectItemCaseSensitive(json, "data");
		cJSON *assignment;
	
		if (data != NULL){
			//define index for traversal of output arr, init memory for output arr 
			int idx = 0;
			output = calloc(get_size(jptr), sizeof(char*));

			//traverse cJSON array
			cJSON_ArrayForEach(assignment, data){
				if (assignment != NULL){
					cJSON *subject_data = cJSON_GetObjectItemCaseSensitive(assignment, "data");
					if (subject_data != NULL){
						cJSON *subject_id = cJSON_GetObjectItemCaseSensitive(subject_data, "subject_id");	
						if (subject_id != NULL && cJSON_IsNumber(subject_id)){
							output[idx] = calloc(STR_ID_SIZE, sizeof(char));
							sprintf(output[idx++], "%d", subject_id -> valueint);
						}
					}
				}
			}
			//NULL terminate
			output[idx] = NULL;
		}
	}

	cJSON_Delete(json);
	return output;
}

/**
 * collects all date information related to a given assignment from the provided cJSON object
 * @param card the destination in which the data is to be stored
 * @param data the cJSON object from which the data is to be sourced
 */
void assignment_dates(Card *card, cJSON *data){
	if (card != NULL && data != NULL){
		cJSON *available = cJSON_GetObjectItemCaseSensitive(data, "available_at");
		if (available != NULL && cJSON_IsString(available)){
			card -> available = convert_time(available -> valuestring);
		}
		
		cJSON *burned = cJSON_GetObjectItemCaseSensitive(data, "burned_at");
		if (burned != NULL && cJSON_IsString(burned)){
			card -> burned = convert_time(burned -> valuestring);
		}

		cJSON *created = cJSON_GetObjectItemCaseSensitive(data, "created_at");
		if (created != NULL && cJSON_IsString(created)){
			card -> created = convert_time(created -> valuestring);
		}

		cJSON *passed = cJSON_GetObjectItemCaseSensitive(data, "passed_at");
		if (passed != NULL && cJSON_IsString(passed)){
			card -> passed = convert_time(passed -> valuestring);
		}

		cJSON *resurrected = cJSON_GetObjectItemCaseSensitive(data, "resurrected_at");
		if (resurrected != NULL && cJSON_IsString(resurrected)){
			card -> resurrected = convert_time(resurrected -> valuestring);
		}

		cJSON *started = cJSON_GetObjectItemCaseSensitive(data, "started_at");
		if (started != NULL && cJSON_IsString(started)){
			card -> started = convert_time(started -> valuestring);
		}

		cJSON *unlocked = cJSON_GetObjectItemCaseSensitive(data, "unlocked_at");
		if (unlocked != NULL && cJSON_IsString(unlocked)){
			card -> unlocked = convert_time(unlocked -> valuestring);
		}
	}
	return;
}

/**
 * classifies the provided card according to subject id, srs stage, and card type
 * @param card the card to be written to
 * @param data the source of the card data
 */
void assignment_categorization(Card *card, cJSON *data){
	if (card != NULL && data != NULL){
		//handles assignment of basic card information
		cJSON *id = cJSON_GetObjectItemCaseSensitive(data, "subject_id");
		if (id != NULL && cJSON_IsNumber(id)){
			card -> subject_id = (uint16_t) id -> valueint;
		}

		cJSON *stage = cJSON_GetObjectItemCaseSensitive(data, "srs_stage");
		if (stage != NULL && cJSON_IsNumber(stage)){
			card -> srs_stage = (uint8_t) stage -> valueint;
		}

		//assigns type flag. this step is crucial for subject_data()
		cJSON *type = cJSON_GetObjectItemCaseSensitive(data, "type");
		if (type != NULL && cJSON_IsString(type)){
			char *str = type -> valuestring;
			if (!strcmp(str, "radical")){
				card -> type = RADICAL;
			}
			if (!strcmp(str, "kanji")){
				card -> type = KANJI;
			}
			if (!strcmp(str, "vocabulary")){
				card -> type = VOCAB;
			}
			if (!strcmp(str, "kana_vocabulary")){
				card -> type = KANA_VOCAB;
			}
		}
	}
	return;
}

/**
 * collates all information related to a given assignment, and puts it in the provided card
 * @param card the destination card
 * @param data the source cJSON object
 */
void assignment_data(Card *card, cJSON *data){
	if (card != NULL && data != NULL){
		cJSON *assignment;
		cJSON_ArrayForEach(assignment, data){
			if (assignment != NULL){
				//handling for top-level "data" key-value pairs
				cJSON *id = cJSON_GetObjectItemCaseSensitive(assignment, "id");	
				if (id != NULL && cJSON_IsNumber(id)){
					card -> assignment_id = (uint32_t) id -> valueint;
				}

				cJSON *url = cJSON_GetObjectItemCaseSensitive(assignment, "url");
				if (url != NULL && cJSON_IsString(url)){
					card -> url = calloc(strlen(url -> valuestring), sizeof(char));
					strcpy(card -> url, url -> valuestring);
				}

				cJSON *updated = cJSON_GetObjectItemCaseSensitive(assignment, "data_updated_at");
				if (updated != NULL && cJSON_IsString(updated)){
					card -> updated = convert_time(updated -> valuestring);
				}

				//the wanikani api has nested structures called "data". i do not know why. 
				cJSON *administrative_data = cJSON_GetObjectItemCaseSensitive(assignment, "data");
				assignment_dates(card, administrative_data);
				assignment_categorization(card, administrative_data);
			}
		}
	}
	return;
}

/**
 * finds radical-specific data for the provided card
 * @param card the object the data is to be inserted into
 * @param data the source of the card data
 */
void subject_radical(Card *card, cJSON *data){
	if (card != NULL && data != NULL){
		card -> type_data.radical.kanji_ids = get_ids(data, "amalgamation_subject_ids");
	}
	return;
}

/**
 * finds kanji-specific data for the provided card
 * @param card the object the data is to be inserted into
 * @param data the source of the card data
 */
void subject_kanji(Card *card, cJSON *data){
	if (card != NULL && data != NULL){
		card -> type_data.kanji.vocab_ids = get_ids(data, "amalgamation_subject_ids");
		card -> type_data.kanji.radical_ids = get_ids(data, "component_subject_ids");
		card -> type_data.kanji.similar_ids = get_ids(data, "visually_similar_subject_ids");
		card -> type_data.kanji.meaning_hint = get_string(data, "meaning_hint");
		card -> type_data.kanji.reading_hint = get_string(data, "reading_hint");
		card -> type_data.kanji.reading_mnemonic = get_string(data, "reading_mnemonic");
		card -> type_data.kanji.readings = get_readings(data);
	}	
	return;
}

/**
 * finds vocab-specific data for the provided card
 * @param card the object the data is to be inserted into
 * @param data the source of the card data
 */
void subject_vocab(Card *card, cJSON *data){
	if (card != NULL && data != NULL){
		card -> type_data.vocab.kanji_ids = get_ids(data, "component_subject_ids");
		card -> type_data.vocab.meaning_mnemonic = get_string(data, "meaning_mnemonic");
		card -> type_data.vocab.reading_mnemonic = get_string(data, "reading_mnemonic");
		card -> type_data.vocab.speech_parts = get_parts_of_speech(data);
		card -> type_data.vocab.readings = get_readings(data);
		card -> type_data.vocab.sentences = get_sentences(data);
	}
	return;
}

/**
 * finds kana_vocab-specific data for the provided card
 * @param card the object the data is to be inserted into
 * @param data the source of the card data
 */ 
void subject_kana_vocab(Card *card, cJSON *data){
	if (card != NULL && data != NULL){
		card -> type_data.kana.meaning_mnemonic = get_string(data, "meaning_mnemonic");
		card -> type_data.kana.speech_parts = get_parts_of_speech(data);
		card -> type_data.kana.sentences = get_sentences(data);
	}
	return;
}

/**
 * determines what type the provided card is, and locates relevant data for it. NOTE: DOES NOTHING IF TYPE FLAG NOT YET SET. ALWAYS RUN assignment_data() FIRST.
 * @param card the card to be filled out
 * @param data the dataset to draw information from
 */
void subject_type(Card *card, cJSON *data){
	if (card != NULL && data != NULL){
		switch (card -> type){
			case RADICAL:
				subject_radical(card, data);
				break;
			case KANJI:
				subject_kanji(card, data);
				break;
			case VOCAB:
				subject_vocab(card, data);
				break;
			case KANA_VOCAB:
				subject_kana_vocab(card, data);
				break;
		}
	}
	return;
}

/**
 * collates all information related to a given subject, and puts it in the provided card
 * @param card the destination card
 * @param data the source cJSON object
 */
void subject_data(Card *card, cJSON *data){
	if (card != NULL && data != NULL){					
		//handles universal subject data
		cJSON *hidden = cJSON_GetObjectItemCaseSensitive(data, "hidden_at");
		if (hidden != NULL && cJSON_IsString(hidden)){
			card -> hidden = convert_time(hidden -> valuestring);
		}

		cJSON *srs_id = cJSON_GetObjectItemCaseSensitive(data, "spaced_repetition_system_id");
		if (srs_id != NULL && cJSON_IsNumber(srs_id)){
			card -> srs_id = (uint16_t) srs_id -> valueint;
		}

		cJSON *level = cJSON_GetObjectItemCaseSensitive(data, "level");
		if (level != NULL && cJSON_IsNumber(level)){
			card -> level = (uint8_t) level -> valueint;
		}

		cJSON *slug = cJSON_GetObjectItemCaseSensitive(data, "slug");
		if (slug != NULL && cJSON_IsString(slug)){
			card -> slug = calloc(strlen(slug -> valuestring), sizeof(char));
			strcpy(card -> slug, slug -> valuestring);
		} 

		cJSON *chars = cJSON_GetObjectItemCaseSensitive(data, "characters");
		if (chars != NULL && cJSON_IsString(chars)){
			card -> chars = calloc(strlen(chars -> valuestring), sizeof(char));
			strcpy(card -> chars, chars -> valuestring);
		}

		//handles type-specific subject data
		subject_type(card, data);
	}
	return;
}

/**
 * synthesizes all data related to a given subject id into a single Card struct
 * @param card the destination for the data
 * @param aptr pointer to the assignment data JSON file
 * @param sptr pointer to the subject data JSON file
 */
void synthesize(Card *card, FILE *aptr, FILE *sptr){
	if (card != NULL && aptr != NULL && sptr != NULL){
		cJSON *aj = parse(aptr);
		cJSON *sj = parse(sptr);
		
		if (aj != NULL && sj != NULL){
			assignment_data(card, aj);
			subject_data(card, sj);
			cJSON_Delete(aj);
			cJSON_Delete(sj);
		}
	}
	return;
}
