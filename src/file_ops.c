#include <stdio.h>
#include "constants.h"

/**
 * determines the size of the provided file
 * @param fptr pointer to the file
 * @return long int size of the file
 */
long int file_size(FILE *fptr){
	long int size;
	fseek(fptr, 0, SEEK_END);
	size = ftell(fptr);
	rewind(fptr);
	return size;
}
