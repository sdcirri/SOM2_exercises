#include <string.h>
#include <stdio.h>

#include "my_string.h"

int main(int argc, char **argv) {
	if(argc < 4) {
		fprintf(stderr, "USAGE:\n\t%s <src> <dst> <max>\n", argv[0]);
		return 1;
	}
	char *dst = my_strncpy(dst, argv[2], my_strlen(argv[2]));
	unsigned to_cp = atoi(argv[3]);
	printf("Stringa sorgente:     %s\n", argv[1]);
	printf("Stringa destinazione: %s\n", dst);
	printf("Caratteri AL PIU' da copiare: %u\n", to_cp);
	my_strncpy(dst, argv[1], to_cp);
	printf("Risultato della copia: %s\n", dst);
	return 0;
}

