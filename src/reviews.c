#include <stdio.h>
#include "struct_ops.h"

void print_review(Card *card){
	printf("TYPE: %s, STRING: %s, MEANING:?\n", card -> subject_type, card -> characters);
}
