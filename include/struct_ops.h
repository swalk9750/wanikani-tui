#ifndef STRUCT_OPS_H
#define STRUCT_OPS_H

//UNITS: Lowest-level structs, only contain int and char pointers
typedef struct Meaning {
	char *meaning;
	int *primary;
	int *accepted_answer;
} Meaning;

typedef struct Auxiliary_Meaning {
	char *meaning;
	char *type;
} Auxiliary_Meaning;

typedef struct Reading {
	char *reading;
	int *primary;
	int *accepted_answer;
	char *type;
} Reading;

typedef struct Context_Sentence {
	char *en;
	char *ja;
} Context_Sentence;

//TYPES: Mid-level structs used for holding type-specific data. Contain int and char pointers, as well as lists of unit pointers
typedef struct Radical {
	int *amalgamation_subject_ids;
	char *characters;
	//implement images
} Radical;
typedef struct Kanji {
	int *amalgamation_subject_ids;
	int *component_subject_ids;
	char *meaning_hint;
	char *reading_hint;
	Reading **readings;
	int *readings_size;
	int *visually_similar_subject_ids;
} Kanji;
typedef struct Vocabulary {
	int *component_subject_ids;
	Context_Sentence **context_sentences;
	int *context_sentences_size;
	char *meaning_mnemonic;
	char **parts_of_speech;
	int *parts_of_speech_size;
	//implement pronunciation_audios (priority 1)
	Reading **readings;
	int *readings_size;
	char *reading_mnemonic;
} Vocabulary;
typedef struct Kana_Vocabulary {
	Context_Sentence **context_sentences;
	int *context_sentences_size;
	char *meaning_mnemonic;
	char **parts_of_speech;
	int *parts_of_speech_size;
	//implement pronunciation_audios (priority 1)
} Kana_Vocabulary;

//CARD: Contains all data pertinent to a given study card
typedef struct Card {
	//assignment data structure
	char *available_at;
	char *burned_at;
	char *created_at;
	int *hidden;
	char *passed_at;
	char *resurrected_at;
	int *srs_stage;
	char *started_at;
	int *subject_id;
	char *subject_type;
	char *unlocked_at;
	//subject data structure
	Auxiliary_Meaning **auxiliary_meanings;
	int *auxiliary_meanings_size;
	char *characters;
	char *document_url;
	char *hidden_at;
	int *lesson_position;
	int *level;
	char *meaning_mnemonic;
	Meaning **meanings;
	int *meanings_size;
	char *slug;
	int *spaced_repetition_system_id;
	//handling type-specific data
	void *type;
} Card;

//DECK: Highest-level struct. Contains an array of cards, and the size of the array
typedef struct Deck {
	Card **cards;
	int size;
} Deck;

Meaning* meaning_init();
Auxiliary_Meaning* aux_init();
Reading* reading_init();
Context_Sentence* context_init();
Radical* radical_init();
Kanji* kanji_init();
Vocabulary* vocab_init();
Kana_Vocabulary* kana_init();
void* type_init(char *type);
Card* card_init(char *type);
Deck* deck_init(int size);
void* type_member(Card *card, char *member);
void* card_member(Card *card, char *member);
void meaning_del(Meaning *meaning);
void aux_del(Auxiliary_Meaning *aux);
void reading_del(Reading *reading);
void context_del(Context_Sentence *context);
void radical_del(Radical *radical);
void kanji_del(Kanji *kanji);
void vocab_del(Vocabulary *vocab);
void kana_del(Kana_Vocabulary *kana);
void type_del(void *type, char *type_str);
void card_del(Card *card);
void deck_del(Deck *deck);

#endif
