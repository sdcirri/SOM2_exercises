#include <string.h>
#include <stdio.h>

#include "my_string.h"

int main(int argc, char **argv) {
	if(argc < 4) {
		fprintf(stderr, "USAGE:\n\t%s <dst> <src> <max>\n", argv[0]);
		return 1;
	}
	unsigned to_cat = atoi(argv[3]);
	char *dst = malloc(my_strlen(argv[1]) + to_cat + 1);
	my_strncpy(dst, argv[1], my_strlen(argv[1]));
	printf("Stringa sorgente:     %s, %u bytes\n", argv[2], my_strlen(argv[2]));
	printf("Stringa destinazione: %s, %u bytes\n", dst, my_strlen(dst));
	printf("Caratteri AL PIU' da concatenare: %u\n", to_cat);
	my_strncat(dst, argv[2], to_cat);
	printf("Risultato della concatenazione: %s\n", dst);
	free(dst);
	return 0;
}

