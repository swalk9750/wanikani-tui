/**
 * @file build_deck.c
 * @brief functions for assembling WaniKani JSON data into structs useful to this program
 *
 * @author Samantha Walk <sw7640@proton.me>
 */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <cjson/cJSON.h>
#include "file_ops.h"
#include "struct_ops.h"
#include "parse_json.h"
#include "constants.h"

/**
 * converts the provided ISO8061 string-encoded timestamp into the format used by this software
 * @param time the ISO8061 string to be converted
 * @return uint32_t the time value encoded as an integer
 */
uint32_t convert_time(char *time){
	//define traversal vars, allocate buffer memory
	uint32_t out = NONE;
	uint16_t idx = 0;
	uint8_t segment = 0;
	uint8_t seg_idx = 0;
	char *buf = calloc(BUFFER_SMALL, sizeof(char));

	//traverse the time string, ending if a null terminator is reached or truncating the time in seconds, whichever comes first
	while (time[idx] != '\0' || time[idx] == '.'){
		//just double checking that the current char is a number before adding it to the buffer
		if (time[idx] >= 48 && time[idx] <= 57){
			buf[seg_idx++] = time[idx];
		}
		//if the next char is going to be a segment boundary, handle appropriately for the current segment, then skip the boundary char
		if (time[idx + 1] == '-' || time[idx + 1] == 'T' || time[idx + 1] == ':' || time[idx + 1] == '.'){
			buf[seg_idx] = '\0';	
			//perform the appropriate bit shift
			switch (segment){
				case 0:
					//a year of 000000 is Y2K in this encoding
					out += (atoi(buf) - Y2K) << YEAR;
					break;
				case 1:
					out += atoi(buf) << MONTH;
					break;
				case 2:
					out += atoi(buf) << DAY;
					break;
				case 3:
					out += atoi(buf) << HOUR;
					break;
				case 4:
					out += atoi(buf) << MINUTE;
					break;
				case 5:
					out += atoi(buf) << SECOND;
					break;
			}
			seg_idx = 0;
			idx++;
		}
		idx++;
	}
	free(buf);
	return out;
}

/**
 * processes the json data in the two provided files into a review or lesson deck
 * @param aptr pointer to the file containing assignment info
 * @param sptr pointer to the file containing subject info (please refer to the WaniKani API specification for details distinguishing the two)
 * @return Deck* pointer to an object of type Deck containing review or lesson cards
 */
Deck* build_deck(FILE *aptr, FILE *sptr){
	uint16_t size = get_size(aptr);
	Deck *out = deck_init(size);	
	out -> size  = size;
	for (int i=0; i<size; i++){
		synthesize(out -> cards + i, aptr, sptr);	
	}
	return out;
}
