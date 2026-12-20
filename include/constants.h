/**
 * @file constants_h
 * @brief contains constants useful to other files in this program
 *
 * @author Samantha Walk <sw7640@proton.me>
 */
#ifndef CONSTANTS_H
#define CONSTANTS_H

//auxiliary meanings can be blacklisted or whitelisted
#define BLACKLIST false
#define WHITELIST true

/**
 * data/time information is stored in a uint32_t variable, always. it uses the following format:
 * 000000	0000	00000	00000	000000	000000
 * YEAR		MONTH	DAY		HOUR	MINUTE	SECOND
 * this is  to say, YEAR is represented by bits 31-26, MONTH by 25-22, DAY by 21-17, HOUR by 16-12, MINUTE by 11-6, and SECOND by 5-0
 * why did i do it this way? wanted to. don't ever question me
 * to make this easier to use, bit masks are defined below
 *
 * notes:
 * 	- YEAR 000000 is the year 2000 CE (or AD, if you're old school) in the gregorian calendar
 * 	- a time value of 00000000000000000000000000000000 is treated as N/A or NULL, since it's unlikely you have any card data from 12 years before the app existed
 */
//bit mask offsets
#define YEAR 26
#define MONTH 22
#define DAY 17
#define HOUR 12
#define MINUTE 6
#define SECOND 0

//useful time macros
#define NONE 0
#define Y2K 2000

//card types - four different types, plus one flag for unitialized type
#define UNSET 0
#define RADICAL 1
#define KANJI 2
#define VOCAB 3
#define KANA_VOCAB 4

//reading types
#define ONYOMI 0
#define KUNYOMI 1
#define NANORI 2

//useful constants for memory allocation
#define DECK_MAX_SIZE 500
#define BUFFER_SMALL 64
#define BUFFER_LARGE 8192
#define STR_ID_SIZE 16

//location indices for user interface
#define QUIT 0
#define MAIN 1
#define LESSONS 2
#define REVIEWS 3
#define SETTINGS 4

#endif
