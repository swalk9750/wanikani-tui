#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "struct_ops.h"

Meaning* meaning_init(){
	Meaning *meaning = calloc(1, sizeof(Meaning));
	meaning -> meaning = NULL;
	meaning -> primary = NULL;
	meaning -> accepted_answer = NULL;
	return meaning;
}

Auxiliary_Meaning* aux_init(){
	Auxiliary_Meaning *aux = calloc(1, sizeof(Auxiliary_Meaning));
	aux -> meaning = NULL;
	aux -> type = NULL;
	return aux;
}

Reading* reading_init(){
	Reading *reading = calloc(1, sizeof(Reading));
	reading -> reading = NULL;
	reading -> primary = NULL;
	reading -> accepted_answer = NULL;
	reading -> type = NULL;
	return reading;
}

Context_Sentence* context_init(){
	Context_Sentence *context = calloc(1, sizeof(Context_Sentence));
	context -> en = NULL;
	context -> ja = NULL;
	return context;
}

Radical* radical_init(){
	Radical *radical = calloc(1, sizeof(Radical));
	radical -> amalgamation_subject_ids = NULL;
	radical -> characters = NULL;
	return radical;
}

Kanji* kanji_init(){
	Kanji *kanji = calloc(1, sizeof(Kanji));
	kanji -> amalgamation_subject_ids = NULL;
	kanji -> component_subject_ids = NULL;
	kanji -> meaning_hint = NULL;
	kanji -> reading_hint = NULL;
	kanji -> readings = NULL;
	kanji -> readings_size = NULL;
	kanji -> visually_similar_subject_ids = NULL;
	return kanji;
}

Vocabulary* vocab_init(){
	Vocabulary *vocab = calloc(1, sizeof(Vocabulary));
	vocab -> component_subject_ids = NULL;
	vocab -> context_sentences = NULL;
	vocab -> context_sentences_size = NULL;
	vocab -> meaning_mnemonic = NULL;
	vocab -> parts_of_speech = NULL;
	vocab -> parts_of_speech_size = NULL;
	vocab -> readings = NULL; 
	vocab -> readings_size = NULL;
	vocab -> reading_mnemonic = NULL;
	return vocab;
}

Kana_Vocabulary* kana_init(){
	Kana_Vocabulary *kana = calloc(1, sizeof(Kana_Vocabulary));
	kana -> context_sentences = NULL; 
	kana -> context_sentences_size = NULL;
	kana -> meaning_mnemonic = NULL;
	kana -> parts_of_speech = NULL;
	kana -> parts_of_speech_size = NULL;
	return kana;
}

void* type_init(char *type){
	if (!strcmp("radical", type)){
		return radical_init();
	}
	else if (!strcmp("kanji", type)){
		return kanji_init();
	}
	else if (!strcmp("vocabulary", type)){
		return vocab_init();
	}
	else if (!strcmp("kana_vocabulary", type)){
		return kana_init();
	}
	else {
		return NULL;
	}
}

Card* card_init(char *type){
	Card *card = calloc(1, sizeof(Card));
	card -> available_at = NULL;
	card -> burned_at = NULL;
	card -> created_at = NULL;
	card -> hidden = NULL;
	card -> passed_at = NULL;
	card -> resurrected_at = NULL;
	card -> srs_stage = NULL;
	card -> started_at = NULL;
	card -> subject_id = NULL;
	card -> subject_type = type;
	card -> unlocked_at = NULL;
	card -> auxiliary_meanings = NULL;
	card -> auxiliary_meanings_size = NULL;
	card -> characters = NULL;
	card -> document_url = NULL;
	card -> hidden_at = NULL;
	card -> lesson_position = NULL;
	card -> level = NULL;
	card -> meaning_mnemonic = NULL;
	card -> meanings = NULL;
	card -> meanings_size = NULL;
	card -> slug = NULL;
	card -> spaced_repetition_system_id = NULL;
	card -> type = type_init(type);
	return card;
}

Deck* deck_init(int size){
	Deck *deck = calloc(1, sizeof(Deck));
	deck -> cards = calloc(size, sizeof(Card *));
	deck -> size = size;
	return deck;
}

void* type_member(Card *card, char *member){
	if (card != NULL && card -> subject_type != NULL){
		char *type = card -> subject_type;
		if (!strcmp("radical", type)){
			Radical *radical = (Radical *) card -> type;
			if (!strcmp("amalgamation_subject_ids", member)){
				return &(radical -> amalgamation_subject_ids);
			}
			else if (!strcmp("characters", member)){
				return &(radical -> characters);
			}
			else {
				return NULL;
			}
		}
		else if (!strcmp("kanji", type)){
			Kanji *kanji = (Kanji *) card -> type;
			if (!strcmp("amalgamation_subject_ids", member)){
				return &(kanji -> amalgamation_subject_ids);
			}
			else if (!strcmp("component_subject_ids", member)){
				return &(kanji -> component_subject_ids);
			}
			else if (!strcmp("meaning_hint", member)){
				return &(kanji -> meaning_hint);
			}
			else if (!strcmp("reading_hint", member)){
				return &(kanji -> reading_hint);
			}
			else if (!strcmp("readings", member)){
				return &(kanji -> readings);
			}
			else if (!strcmp("readings_size", member)){
				return &(kanji -> readings_size);
			}
			else if (!strcmp("visually_similar_subject_ids", member)){
				return &(kanji -> visually_similar_subject_ids);
			}
			else {
				return NULL;
			}
		}
		else if (!strcmp("vocabulary", type)){
			Vocabulary *vocab = (Vocabulary *) card -> type;
			if (!strcmp("component_subject_ids", member)){
				return &(vocab -> component_subject_ids);
			}
			else if (!strcmp("context_sentences", member)){
				return &(vocab -> context_sentences);
			}
			else if (!strcmp("context_sentences_size", member)){
				return &(vocab -> context_sentences_size);
			}
			else if (!strcmp("meaning_mnemonic", member)){
				return &(vocab -> meaning_mnemonic);
			}
			else if (!strcmp("parts_of_speech", member)){
				return &(vocab -> parts_of_speech);
			}
			else if (!strcmp("parts_of_speech_size", member)){
				return &(vocab -> parts_of_speech_size);
			}
			else if (!strcmp("readings", member)){
				return &(vocab -> readings);
			}
			else if (!strcmp("readings_size", member)){
				return &(vocab -> readings_size);
			}
			else if (!strcmp("reading_mnemonic", member)){
				return &(vocab -> reading_mnemonic);
			}
			else {
				return NULL;
			}
		}
		else if (!strcmp("kana_vocabulary", type)){
			Kana_Vocabulary *kana = (Kana_Vocabulary *) card -> type;
			if (!strcmp("context_sentences", member)){
				return &(kana -> context_sentences);
			}
			else if (!strcmp("context_sentences_size", member)){
				return &(kana -> context_sentences_size);
			}
			else if (!strcmp("meaning_mnemonic", member)){
				return &(kana -> meaning_mnemonic);
			}
			else if (!strcmp("parts_of_speech", member)){
				return &(kana -> parts_of_speech);
			}
			else if (!strcmp("parts_of_speech_size", member)){
				return &(kana -> parts_of_speech_size);
			}
			else {
				return NULL;
			}
		}
		else {
			return NULL;
		}
	}
	else {
		return NULL;
	}
}

void* card_member(Card *card, char *member){
	if (card != NULL && member != NULL){
		if (!strcmp("available_at", member)){
			return &(card -> available_at);
		}
		else if (!strcmp("burned_at", member)){
			return &(card -> burned_at);
		}
		else if (!strcmp("created_at", member)){
			return &(card -> created_at);
		}
		else if (!strcmp("hidden", member)){
			return &(card -> hidden);
		}
		else if (!strcmp("passed_at", member)){
			return &(card -> passed_at);
		}
		else if (!strcmp("resurrected_at", member)){
			return &(card -> resurrected_at);
		}
		else if (!strcmp("srs_stage", member)){
			return &(card -> srs_stage);
		}
		else if (!strcmp("started_at", member)){
			return &(card -> started_at);
		}
		else if (!strcmp("subject_id", member)){
			return &(card -> subject_id);
		}
		else if (!strcmp("subject_type", member)){
			return &(card -> subject_type);
		}
		else if (!strcmp("unlocked_at", member)){
			return &(card -> unlocked_at);
		}
		else if (!strcmp("auxiliary_meanings", member)){
			return &(card -> auxiliary_meanings);
		}
		else if (!strcmp("auxiliary_meanings_size", member)){
			return &(card -> auxiliary_meanings_size);
		}
		else if (!strcmp("characters", member)){
			return &(card -> characters);
		}
		else if (!strcmp("document_url", member)){
			return &(card -> document_url);
		}
		else if (!strcmp("hidden_at", member)){
			return &(card -> hidden_at);
		}
		else if (!strcmp("lesson_position", member)){
			return &(card -> lesson_position);
		}
		else if (!strcmp("level", member)){
			return &(card -> level);
		}
		else if (!strcmp("meaning_mnemonic", member)){
			return &(card -> meaning_mnemonic);
		}
		else if (!strcmp("meanings", member)){
			return &(card -> meanings);
		}
		else if (!strcmp("meanings_size", member)){
			return &(card -> meanings_size);
		}
		else if (!strcmp("slug", member)){
			return &(card -> slug);
		}
		else if (!strcmp("spaced_repetition_system_id", member)){
			return &(card -> spaced_repetition_system_id);
		}
		else if (!strcmp("type", member)){
			return &(card -> type);
		}
		else {
			return type_member(card, member);
		}
	}
	else {
		return NULL;
	}
}

void meaning_del(Meaning *meaning){
	if (meaning != NULL){
		if (meaning -> meaning != NULL){
			free(meaning -> meaning);
		}
		if (meaning -> primary != NULL){
			free(meaning -> primary);
		}
		if (meaning -> accepted_answer != NULL){
			free(meaning -> accepted_answer);
		}
		free(meaning);
	}
	return;
}

void aux_del(Auxiliary_Meaning *aux){
	if (aux != NULL){
		if (aux -> meaning != NULL){
			free(aux -> meaning);
		}
		if (aux -> type != NULL){
			free(aux -> type);
		}
		free(aux);
	}
	return;
}

void reading_del(Reading *reading){
	if (reading != NULL){
		if (reading -> reading != NULL){
			free(reading -> reading);
		}
		if (reading -> primary != NULL){
			free(reading -> primary);
		}
		if (reading -> accepted_answer != NULL){
			free(reading -> accepted_answer);
		}
		if (reading -> type != NULL){
			free(reading -> type);
		}
		free(reading);
	}
	return;
}

void context_del(Context_Sentence *context){
	if (context != NULL){
		if (context -> en != NULL){
			free(context -> en);
		}
		if (context -> ja != NULL){
			free(context -> ja);
		}
		free(context);
	}
	return;
}

void radical_del(Radical *radical){
	if (radical != NULL){
		if (radical -> amalgamation_subject_ids != NULL){
			free(radical -> amalgamation_subject_ids);
		}
		if (radical -> characters != NULL){
			free(radical -> characters);
		}
		free(radical);
	}
	return;
}

void kanji_del(Kanji *kanji){
	if (kanji != NULL){
		if (kanji -> amalgamation_subject_ids != NULL){
			free(kanji -> amalgamation_subject_ids);
		}
		if (kanji -> component_subject_ids != NULL){
			free(kanji -> component_subject_ids);
		}
		if (kanji -> meaning_hint != NULL){
			free(kanji -> meaning_hint);
		}
		if (kanji -> reading_hint != NULL){
			free(kanji -> reading_hint);
		}
		if (kanji -> readings != NULL){
			for (int i=0; i<*(kanji -> readings_size); i++){
				if (*(kanji -> readings + i) != NULL){
					reading_del(*(kanji -> readings + i));
				}
			}
			free(kanji -> readings);
			free(kanji -> readings_size);
		}
		if (kanji -> visually_similar_subject_ids != NULL){
			free(kanji -> visually_similar_subject_ids);
		}
		free(kanji);
	}
	return;
}

void vocab_del(Vocabulary *vocab){
	if (vocab != NULL){
		if (vocab -> component_subject_ids != NULL){
			free(vocab -> component_subject_ids);
		}
		if (vocab -> context_sentences != NULL){
			for (int i=0; i<*(vocab -> context_sentences_size); i++){
				if (*(vocab -> context_sentences + i) != NULL){
					context_del(*(vocab -> context_sentences + i));
				}
			}
			free(vocab -> context_sentences);
			free(vocab -> context_sentences_size);
		}
		if (vocab -> meaning_mnemonic != NULL){
			free(vocab -> meaning_mnemonic);
		}
		if (vocab -> parts_of_speech != NULL){
			for (int j=0; j<*(vocab -> parts_of_speech_size); j++){
				if (*(vocab -> parts_of_speech + j) != NULL){
					free(*(vocab -> parts_of_speech + j));
				}
			}
			free(vocab -> parts_of_speech);
			free(vocab -> parts_of_speech_size);
		}
		if (vocab -> readings != NULL){
			for (int k=0; k<*(vocab -> readings_size); k++){
				if (*(vocab -> readings + k) != NULL){
					reading_del(*(vocab -> readings + k));
				}
			}
			free(vocab -> readings);
			free(vocab -> readings_size);
		}
		if (vocab -> reading_mnemonic != NULL){
			free(vocab -> reading_mnemonic);
		}
		free(vocab);
	}
	return;
}

void kana_del(Kana_Vocabulary *kana){
	if (kana != NULL){
		if (kana -> context_sentences != NULL){
			for (int i=0; i<*(kana -> context_sentences_size); i++){
				if (*(kana -> context_sentences + i) != NULL){
					context_del(*(kana -> context_sentences + i));
				}
			}
			free(kana -> context_sentences);
			free(kana -> context_sentences_size);
		}
		if (kana -> meaning_mnemonic != NULL){
			free(kana -> meaning_mnemonic);
		}
		if (kana -> parts_of_speech != NULL){
			for (int j=0; j<*(kana -> parts_of_speech_size); j++){
				if (*(kana -> parts_of_speech + j) != NULL){
					free(*(kana -> parts_of_speech + j));
				}
			}
			free(kana -> parts_of_speech);
			free(kana -> parts_of_speech_size);
		}
		free(kana);
	}
	return;
}

void type_del(void *type, char *type_str){
	if (type != NULL && type_str != NULL){
		if (!strcmp("radical", type_str)){
			radical_del((Radical *) type);
		}
		else if (!strcmp("kanji", type_str)){
			kanji_del((Kanji *) type);
		}
		else if (!strcmp("vocabulary", type_str)){
			vocab_del((Vocabulary *) type);
		}
		else if (!strcmp("kana_vocabulary", type_str)){
			kana_del((Kana_Vocabulary *) type);
		}
	}
	return;
}

void card_del(Card *card){
	if (card != NULL){
		char *type;
		if (card -> available_at != NULL){
		free(card -> available_at);
		}
		if (card -> burned_at != NULL){
		free(card -> burned_at);
		}
		if (card -> created_at != NULL){
		free(card -> created_at);
		}
		if (card -> hidden != NULL){
		free(card -> hidden);
		}
		if (card -> passed_at != NULL){
		free(card -> passed_at);
		}
		if (card -> resurrected_at != NULL){
		free(card -> resurrected_at);
		}
		if (card -> srs_stage != NULL){
		free(card -> srs_stage);
		}
		if (card -> started_at != NULL){
		free(card -> started_at);
		}
		if (card -> subject_id != NULL){
		free(card -> subject_id);
		}
		if (card -> subject_type != NULL){
			type = card -> subject_type;
		}
		if (card -> unlocked_at != NULL){
			free(card -> unlocked_at);
		}
		if (card -> auxiliary_meanings != NULL){
			for (int i=0; i<*(card -> auxiliary_meanings_size); i++){
				if (*(card -> auxiliary_meanings + i) != NULL){
					aux_del(*(card -> auxiliary_meanings + i));
				}
			}
			free(card -> auxiliary_meanings);
		}
		if (card -> characters != NULL){
			free(card -> characters);
		}
		if (card -> document_url != NULL){
			free(card -> document_url);
		}
		if (card -> hidden_at != NULL){
			free(card -> hidden_at);
		}
		if (card -> lesson_position != NULL){
			free(card -> lesson_position);
		}
		if (card -> level != NULL){
			free(card -> level);
		}
		if (card -> meaning_mnemonic != NULL){
			free(card -> meaning_mnemonic);
		}
		if (card -> meanings != NULL){
			for (int j=0; j<*(card -> meanings_size); j++){
				if (*(card -> meanings + j) != NULL){
					meaning_del(*(card -> meanings + j));
				}
			}
			free(card -> meanings);
		}
		if (card -> slug != NULL){
			free(card -> slug);
		}
		if (card -> spaced_repetition_system_id != NULL){
			free(card -> spaced_repetition_system_id);
		}
		if (card -> type != NULL && type != NULL){
			type_del(card -> type, type);
		}
		free(card);
	}
	return;
}

void deck_del(Deck *deck){
	if (deck != NULL){
		for (int i=0; i<(deck -> size); i++){
			Card *current = (deck -> cards)[i];
			if (current != NULL){
				card_del(current);
			}
		}
		free(deck -> cards);
		free(deck);
	}
	return;
}
