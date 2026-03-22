// Lettura di una stringa di lunghezza arbitraria da stdin con getchar()

#include <stdlib.h>
#include <stdio.h>

int main() {
	char buff, *s = malloc(0);
	size_t l = 0;
	printf("Inserisci una stringa: ");
	while((buff = getchar()) != '\n') {
		s = realloc(s, ++l);
		s[l - 1] = buff;
	}
	printf("Stringa letta: %s\n", s);
	free(s);
	return 0;
}

