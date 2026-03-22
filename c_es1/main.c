#include <stdlib.h>
#include <string.h>
#include <stdio.h>

int main(int argc, char **argv) {
	if(argc < 2) {
		printf("Nessun file fornito!\n");
		return 1;
	}
	else {
		char **lines = malloc(0);
		char *buf = malloc(100);
		FILE *f = fopen(argv[1], "r");
		size_t n;
		for(n = 1; fgets(buf, 100, f) != NULL; n++) {
			size_t len = strlen(buf);
			lines = realloc(lines, n * sizeof(char*));
			lines[n - 1] = malloc(len);
			strncpy(lines[n - 1], buf, len);
		}
		free(buf);
		fclose(f);
		printf("Il file ha %zu linee\n", n);
		size_t i = 0;
		buf = malloc(5);
		while(i < 1 || i > n) {
			printf("Inserisci il numero della riga da visualizzare: ");
			fgets(buf, 5, stdin);
			sscanf(buf, "%zu", &i);
		}
		free(buf);
		printf("Contenuto della riga n°%zu:\n\t%s\n", i, lines[i - 1]);
		return 0;
	}
}

