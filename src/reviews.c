#include <stdio.h>
#include "struct_ops.h"
#include "constants.h"

void print_review(Card *card){
	printf("TYPE: %d, STRING: %s, MEANING:?\n", card -> type, card -> chars);
}
