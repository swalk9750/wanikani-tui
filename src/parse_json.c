#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <cjson/cJSON.h>
#include "file_ops.h"
#include "struct_ops.h"
#include "build_deck.h"

#define STR_ID_SIZE 8

/**
 * finds the number of entries returned by a wanikani api call
 * @param jptr pointer to the json file created by the api call
 * @return uint16_t number of entries in the file, or UINT16_MAX if the file couldn't be parsed
 */
uint16_t get_size(FILE *jptr){
	//define output, size, and file buffer vars, init memory for buffer
	uint16_t output = UINT16_MAX;
	long int size = file_size(jptr);
	char *buffer = calloc(size + 1, sizeof(char));

	//read file contents into buffer, returns early if failure
	if (fread(buffer, sizeof(char), size / sizeof(char), jptr) != size * sizeof(char)){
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
			output = (uint16_t) total_count -> valueint;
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
	if (fread(buffer, sizeof(char), size / sizeof(char), jptr) != size * sizeof(char)){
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
		//free cJSON obj, NULL terminate
		cJSON_Delete(assignment);
		output[idx] = NULL;
	}

	//free memory and return
	free(buffer);
	return output;
}

//TODO: please dear god break this up

/**
 * synthesizes all data related to a given subject id into a single Card struct
 * @param Card *card the destination for the data
 * @param aptr pointer to the assignment data JSON file
 * @param sptr pointer to the subject data JSON file
 */
void synthesize(Card *card, FILE *aptr, FILE *sptr){
	//allocate buffer memory
	long int asize = get_size(aptr);
	long int ssize = get_size(sptr);
	char *abuff = calloc(asize + 1, sizeof(char));
	char *sbuff = calloc(ssize + 1, sizeof(char));

	//reads file contents into buffers, returns early if failure
	if (fread(abuff, sizeof(char), asize / sizeof(char), aptr) != asize * sizeof(char) || fread(sbuff, sizeof(char), ssize / sizeof(char), sptr) != ssize * sizeof(char)){
		free(abuff);
		free(sbuff);
		return;
	}

	//null terminate both buffers
	abuff[asize] = '\0';
	sbuff[ssize] = '\0';

	//begin cJSON parse procedure
	cJSON *aj = cJSON_Parse(abuff);
	cJSON *sj = cJSON_Parse(sbuff);

	//error checking
	if (aj == NULL || sj == NULL){
		const char *err = cJSON_GetErrorPtr();
		if (err != NULL){
			printf("cJSON parse error %s\n", err);
		}
		return;
	}
	else {
		uint8_t idx = 0; 
		//gathering assignment data
		cJSON *data = cJSON_GetObjectItemCaseSensitive(aj, "data");
		cJSON *assignment;
		if (data != NULL){
			cJSON_ArrayForEach(assignment, data){
				//highest level card data
				cJSON *id = cJSON_GetObjectItemCaseSensitive(assignment, "id");
				cJSON *url = cJSON_GetObjectItemCaseSensitive(assignment, "url");
				cJSON *updated = cJSON_GetObjectItemCaseSensitive(assignment, "data_updated_at");
				if (id != NULL && cJSON_IsNumber(id)){
					card -> assignment_id = (uint32_t) id -> valueint;
				}
				if (url != NULL && cJSON_IsString(url)){
					card -> url = calloc(strlen(url -> valuestring), sizeof(char));
					strcpy(card -> url, url -> valuestring);
				}
				if (updated != NULL && cJSON_IsString(updated)){
					card -> updated = convert_time(updated -> valuestring);
				}

				//lowest level card data
				cJSON *card_data = cJSON_GetObjectItemCaseSensitive(assignment, "data");
				if (card_data != NULL){
					//timestamps
					cJSON *available = cJSON_GetObjectItemCaseSensitive(card_data, "available_at");
					cJSON *burned = cJSON_GetObjectItemCaseSensitive(card_data, "burned_at");
					cJSON *created = cJSON_GetObjectItemCaseSensitive(card_data, "created_at");
					cJSON *passed = cJSON_GetObjectItemCaseSensitive(card_data, "passed_at");
					cJSON *resurrected = cJSON_GetObjectItemCaseSensitive(card_data, "resurrected_at");
					cJSON *started = cJSON_GetObjectItemCaseSensitive(card_data, "started_at");
					cJSON *unlocked = cJSON_GetObjectItemCaseSensitive(card_data, "unlocked_at");
					
					if (available != NULL && cJSON_IsString(available)){
						card -> available = convert_time(available -> valuestring);
					}
					if (burned != NULL && cJSON_IsString(burned)){
						card -> burned = convert_time(burned -> valuestring);
					}
					if (created != NULL && cJSON_IsString(created)){
						card -> created = convert_time(created -> valuestring);
					}
					if (passed != NULL && cJSON_IsString(passed)){
						card -> passed = convert_time(passed -> valuestring);
					}
					if (resurrected != NULL && cJSON_IsString(resurrected)){
						card -> resurrected = convert_time(resurrected -> valuestring);
					}
					if (started != NULL && cJSON_IsString(started)){
						card -> started = convert_time(started -> valuestring);
					}
					if (unlocked != NULL && cJSON_IsString(unlocked)){
						card -> unlocked = convert_time(unlocked -> valuestring);
					}

					//id, stage
					cJSON *subject = cJSON_GetObjectItemCaseSensitive(card_data, "subject_id");
					cJSON *stage = cJSON_GetObjectItemCaseSensitive(card_data, "srs_stage");

					if (subject != NULL && cJSON_IsNumber(subject)){
						card -> subject_id = (uint16_t) subject -> valueint;
					}
					if (stage != NULL && cJSON_IsNumber(stage)){
						card -> srs_stage = (uint8_t) stage -> valueint;
					}

					//type handling
					cJSON *type = cJSON_GetObjectItemCaseSensitive(card_data, "subject_type");
					if (type != NULL && cJSON_IsString(type)){
						char *check = type -> valuestring;
						if (!strcmp(check, "radical")){
							card -> type = RADICAL;
						}
						else if (!strcmp(check, "kanji")){
							card -> type = KANJI;
						}
						else if (!strcmp(check, "vocabulary")){
							card -> type = VOCAB;
						}
						else if (!strcmp(check, "kana_vocabulary")){
							card -> type = KANA_VOCAB;
						}
					}
				}
			}
		}

		//switching gears to subject data
		data = cJSON_GetObjectItemCaseSensitive(cJSON_GetObjectItemCaseSensitive(sj, "data"), "data");
		cJSON *subject;
		if (data != NULL){
			cJSON_ArrayForEach(subject, data){
				//timestamp, id, level, slug, characters
				cJSON *hidden = cJSON_GetObjectItemCaseSensitive(subject, "hidden_at");
				cJSON *srs_id = cJSON_GetObjectItemCaseSensitive(subject, "spaced_repetition_system_id");
				cJSON *level = cJSON_GetObjectItemCaseSensitive(subject, "level");
				cJSON *slug = cJSON_GetObjectItemCaseSensitive(subject, "slug");
				cJSON *chars = cJSON_GetObjectItemCaseSensitive(subject, "characters");

				if (hidden != NULL && cJSON_IsString(hidden)){
					card -> hidden = convert_time(hidden -> valuestring);
				}
				if (srs_id != NULL && cJSON_IsNumber(srs_id)){
					card -> srs_id = (uint16_t) srs_id -> valueint;
				}
				if (level != NULL && cJSON_IsNumber(level)){
					card -> level = (uint8_t) level -> valueint;
				}
				if (slug != NULL && cJSON_IsString(slug)){
					card -> slug = calloc(strlen(slug -> valuestring), sizeof(char));
					strcpy(card -> slug, slug -> valuestring);
				}
				if (chars != NULL && cJSON_IsString(chars)){
					card -> chars = calloc(strlen(chars -> valuestring), sizeof(char));
					strcpy(card -> chars, chars -> valuestring);
				}

				//type-specific
				switch (card -> type){
					case RADICAL:
						cJSON *amalg = cJSON_GetObjectItemCaseSensitive(subject, "amalgamation_subject_ids");
						if (amalg != NULL && cJSON_IsArray(amalg)){
							card -> type_data.radical.kanji_ids = calloc(cJSON_GetArraySize(amalg), sizeof(uint16_t));
							cJSON *single_id;
							cJSON_ArrayForEach(single_id, amalg){
								if (single_id != NULL && cJSON_IsNumber(single_id)){
									card -> type_data.radical.kanji_ids[idx++] = (uint16_t) single_id -> valueint;
								}
							}
							idx = 0;
						}
						break;
					case KANJI:
						//ids
						cJSON *vocab_amalg = cJSON_GetObjectItemCaseSensitive(subject, "amalgamation_subject_ids");
						cJSON *comp_ids = cJSON_GetObjectItemCaseSensitive(subject, "component_subject_ids");
						cJSON *similar = cJSON_GetObjectItemCaseSensitive(subject, "visually_similar_subject_ids");

						if (vocab_amalg != NULL && cJSON_IsArray(vocab_amalg)){
							card -> type_data.kanji.vocab_ids = calloc(cJSON_GetArraySize(vocab_amalg), sizeof(uint16_t));
							cJSON *voc_id;
							cJSON_ArrayForEach(voc_id, vocab_amalg){
								if (voc_id != NULL && cJSON_IsNumber(voc_id)){
									card -> type_data.kanji.vocab_ids[idx++] = (uint16_t) voc_id -> valueint;
								}
							}
							idx = 0;
						}
						if (comp_ids != NULL && cJSON_IsArray(comp_ids)){
							card -> type_data.kanji.radical_ids = calloc(cJSON_GetArraySize(comp_ids), sizeof(uint16_t));
							cJSON *com_id;
							cJSON_ArrayForEach(com_id, comp_ids){
								if (com_id != NULL && cJSON_IsNumber(com_id)){
									card -> type_data.kanji.radical_ids[idx++] = (uint16_t) com_id -> valueint;
								}
							}
							idx = 0;
						}
						if (similar != NULL && cJSON_IsArray(similar)){
							card -> type_data.kanji.similar_ids = calloc(cJSON_GetArraySize(similar), sizeof(uint16_t));
							cJSON *sim_id;
							cJSON_ArrayForEach(sim_id, similar){
								if (sim_id != NULL && cJSON_IsNumber(sim_id)){
									card -> type_data.kanji.similar_ids[idx++] = (uint16_t) sim_id ->  valueint;
								}
							}
							idx = 0;
						}

						//strings
						cJSON *mint = cJSON_GetObjectItemCaseSensitive(subject, "meaning_hint");
						cJSON *rint = cJSON_GetObjectItemCaseSensitive(subject, "reading_hint");
						cJSON *mnem = cJSON_GetObjectItemCaseSensitive(subject, "reading_mnemonic");

						if (mint != NULL && cJSON_IsString(mint)){
							card -> type_data.kanji.meaning_hint = calloc(strlen(mint -> valuestring), sizeof(char));
							strcpy(card -> type_data.kanji.meaning_hint, mint -> valuestring);
						}
						if (rint != NULL && cJSON_IsString(rint)){
							card -> type_data.kanji.reading_hint = calloc(strlen(rint -> valuestring), sizeof(char));
							strcpy(card -> type_data.kanji.reading_hint, rint -> valuestring);
						}
						if (mnem != NULL && cJSON_IsString(mnem)){
							card -> type_data.kanji.reading_mnemonic = calloc(strlen(mnem -> valuestring), sizeof(char));
							strcpy(card -> type_data.kanji.reading_mnemonic, mnem -> valuestring);
						}

						//handling creation of readings objects
						cJSON *readings = cJSON_GetObjectItemCaseSensitive(subject, "readings");
						if (readings != NULL && cJSON_IsArray(readings)){
							Reading *arr = calloc(cJSON_GetArraySize(readings), sizeof(Reading));
							cJSON *reading;
							cJSON_ArrayForEach(reading, readings){
								if (reading != NULL){
									cJSON *type = cJSON_GetObjectItemCaseSensitive(reading, "type");
									cJSON *read = cJSON_GetObjectItemCaseSensitive(reading, "reading");
									cJSON *primary = cJSON_GetObjectItemCaseSensitive(reading, "primary");
									cJSON *accepted = cJSON_GetObjectItemCaseSensitive(reading, "accepted_answer");
									
									//checks type, assigns corresponding integer value
									if (type != NULL && cJSON_IsString(type)){
										if (!strcmp(type -> valuestring, "onyomi")){
											card -> type_data.kanji.readings[idx].type = ONYOMI;
										}
										else if (!strcmp(type -> valuestring, "kunyomi")){
											card -> type_data.kanji.readings[idx].type = KUNYOMI;
										}
										else if (!strcmp(type -> valuestring, "nanori")){
											card -> type_data.kanji.readings[idx].type = NANORI;
										}
									}
									if (read != NULL && cJSON_IsString(read)){
										card -> type_data.kanji.readings[idx].reading = calloc(strlen(read -> valuestring), sizeof(char));
										strcpy(card -> type_data.kanji.readings[idx].reading, read -> valuestring);
									}
									if (primary != NULL && cJSON_IsBool(primary)){
										card -> type_data.kanji.readings[idx].main = cJSON_IsTrue(primary);
									}
									if (accepted != NULL && cJSON_IsBool(accepted)){
										card -> type_data.kanji.readings[idx].accepted = cJSON_IsTrue(primary);
									}
									idx++;
								}
							}
							idx = 0;
						}
						break;
					case VOCAB:
						//id
						cJSON *component = cJSON_GetObjectItemCaseSensitive(subject, "component_subject_ids");

						if (component != NULL && cJSON_IsArray(component)){
							card -> type_data.vocab.kanji_ids = calloc(cJSON_GetArraySize(component), sizeof(uint16_t));
							cJSON *indiv;
							cJSON_ArrayForEach(indiv, component){
								if (indiv != NULL && cJSON_IsNumber(indiv)){
									card -> type_data.vocab.kanji_ids[idx++] = (uint16_t) indiv -> valueint;
								}
							}
							idx = 0;
						}

						//strings
						cJSON *mean_mnem = cJSON_GetObjectItemCaseSensitive(subject, "meaning_mnemonic");
						cJSON *read_mnem = cJSON_GetObjectItemCaseSensitive(subject, "reading_mnemonic");
						cJSON *speech_parts = cJSON_GetObjectItemCaseSensitive(subject, "parts_of_speech");

						if (mean_mnem != NULL && cJSON_IsString(mean_mnem)){
							card -> type_data.vocab.meaning_mnemonic = calloc(strlen(mean_mnem -> valuestring), sizeof(char));
							strcpy(card -> type_data.vocab.meaning_mnemonic, mean_mnem -> valuestring);
						}
						if (read_mnem != NULL && cJSON_IsString(read_mnem)){
							card -> type_data.vocab.reading_mnemonic = calloc(strlen(read_mnem -> valuestring), sizeof(char));
							strcpy(card -> type_data.vocab.reading_mnemonic, read_mnem -> valuestring);
						}
						if (speech_parts != NULL && cJSON_IsArray(speech_parts)){
							card -> type_data.vocab.speech_parts = calloc(cJSON_GetArraySize(speech_parts), sizeof(char *));
							cJSON *part;
							cJSON_ArrayForEach(part, speech_parts){
								if (part != NULL && cJSON_IsString(part)){
									card -> type_data.vocab.speech_parts[idx] = calloc(strlen(part -> valuestring), sizeof(char));
									strcpy(card -> type_data.vocab.speech_parts[idx++], part -> valuestring);
								}
							}
							idx = 0;
						}

						//handling creation of reading objects
						cJSON *readings = cJSON_GetObjectItemCaseSensitive(subject, "readings");
						if (readings != NULL && cJSON_IsArray(readings)){
							card -> type_data.vocab.readings = calloc(cJSON_GetArraySize(readings), sizeof(Reading));
							cJSON *reading;
							cJSON_ArrayForEach(reading, readings){
								if (reading != NULL){
									cJSON *type = cJSON_GetObjectItemCaseSensitive(reading, "type");
									cJSON *read = cJSON_GetObjectItemCaseSensitive(reading, "reading");
									cJSON *primary = cJSON_GetObjectItemCaseSensitive(reading, "primary");
									cJSON *accepted = cJSON_GetObjectItemCaseSensitive(reading, "accepted");

									if (type != NULL && cJSON_IsString(type)){
										if (!strcmp(type -> valuestring, "onyomi")){
											card -> type_data.vocab.readings[idx].type = ONYOMI;
										}
										else if (!strcmp(type -> valuestring, "kunyomi")){
											card -> type_data.vocab.readings[idx].type = KUNYOMI;
										}
										else if (!strcmp(type -> valuestring, "nanori")){
											card -> type_data.vocab.readings[idx].type = NANORI;
										}
									}
									if (read != NULL && cJSON_IsString(read)){
										card -> type_data.vocab.readings[idx].reading = calloc(strlen(read -> valuestring), sizeof(char));
										strcpy(card -> type_data.vocab.readings[idx].reading, read -> valuestring);
									}
									if (primary != NULL && cJSON_IsBool(primary)){
										card -> type_data.vocab.readings[idx].main = cJSON_IsTrue(primary);
									}
									if (accepted != NULL && cJSON_IsBool(accepted)){
										card -> type_data.vocab.readings[idx].main = cJSON_IsTrue(accepted);
									}
									idx++;
								}
							}
							idx = 0;
						}

						//handles creation of sentence objects
						cJSON *sentences = cJSON_GetObjectItemCaseSensitive(subject, "context_sentences");
						if (sentences != NULL && cJSON_IsArray(sentences)){
							card -> type_data.vocab.sentences = calloc(cJSON_GetArraySize(sentences), sizeof(Sentence));
							cJSON *sentence;
							cJSON_ArrayForEach(sentence, sentences){
								if (sentence != NULL){
									cJSON *ja = cJSON_GetObjectItemCaseSensitive(sentence, "ja");
									cJSON *en = cJSON_GetObjectItemCaseSensitive(sentence, "en");

									if (ja != NULL && cJSON_IsString(ja)){
										card -> type_data.vocab.sentences[idx].ja = calloc(strlen(ja -> valuestring), sizeof(char));
										strcpy(card -> type_data.vocab.sentences[idx].ja, ja -> valuestring);
									}
									if (en != NULL && cJSON_IsString(en)){
										card -> type_data.vocab.sentences[idx].en = calloc(strlen(en -> valuestring), sizeof(char));
										strcpy(card -> type_data.vocab.sentences[idx].en, en -> valuestring);
									}
									idx++;
								}
							}
							idx = 0;
						}
						break;
					case KANA_VOCAB:
						//strings
						cJSON *mean_mnem = cJSON_GetObjectItemCaseSensitive(subject, "meaning_mnemonic");
						cJSON *speech_parts = cJSON_GetObjectItemCaseSensitive(subject, "parts_of_speech");

						if (mean_mnem != NULL && cJSON_IsString(mean_mnem)){
							card -> type_data.kana.meaning_mnemonic = calloc(strlen(mean_mnem -> valuestring), sizeof(char));
							strcpy(card -> type_data.kana.meaning_mnemonic, mean_mnem -> valuestring);
						}
						if (speech_parts != NULL && cJSON_IsArray(speech_parts)){
							card -> type_data.kana.speech_parts = calloc(cJSON_GetArraySize(speech_parts), sizeof(char *));
							cJSON *part;
							cJSON_ArrayForEach(part, speech_parts){
								if (part != NULL && cJSON_IsString(part)){
									card -> type_data.kana.speech_parts[idx] = calloc(strlen(part -> valuestring), sizeof(char));
									strcpy(type_data.kana.speech_parts[idx++], part -> valuestring);
								}
							}
							idx = 0;
						}

						//handles creation of sentence objects
						cJSON *sentences = cJSON_GetObjectItemCaseSensitive(subject, "context_sentences");

						if (sentences != NULL && cJSON_IsArray(sentences)){
							card -> type_data.kana.sentences = calloc(cJSON_GetArraySize(sentences), sizeof(Sentence));
							cJSON *sentence;
							cJSON_ArrayForEach(sentence, sentences){
								if (sentence != NULL){
									cJSON *ja = cJSON_GetObjectItemCaseSensitive(sentence, "ja");
									cJSON *en = cJSON_GetObjectItemCaseSensitive(sentence, "en");

									if (ja != NULL && cJSON_IsString(ja)){
										card -> type_data.kana.sentences[idx].ja = calloc(strlen(ja -> valuestring), sizeof(char));
										strcpy(card -> type_data.kana.sentences[idx].ja, ja -> valuestring);
									}
									if (en != NULL && cJSON_IsString(en)){
										card -> type_data.kana.sentences[idx].en = calloc(strlen(en -> valuestring), sizeof(char));
										strcpy(card -> type_data.kana.sentences[idx].en, en -> valuestring);
									}
									idx++;
								}
							}
							idx = 0;
						}
						break;
				}
			}
		}
	}

	cJSON_Delete(aj);
	cJSON_Delete(sj);

	return;
}
