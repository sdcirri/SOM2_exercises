#include <stdlib.h>
#include <string.h>
#include <stdio.h>

int main(int argc, char **argv) {
	size_t s1, s2;
	if(argc < 3 || (s1 = atoi(argv[1])) + (s2 = atoi(argv[2])) < 2) {
		printf("USAGE:\n\t%s <size1> <size2>\n", argv[0]);
		return 1;
	}
	char *m1 = malloc(s1), *m2 = malloc(s2);
	if(m1 == NULL || m2 == NULL)
		return 2;

	char fn[255];
	fgets(fn, 255, stdin);
	for(size_t i = 0; i < strlen(fn); i++)
		if(fn[i] == '\n') {
			fn[i] = '\0';
			break;
		}

	FILE *f = fopen(fn, "r");
	if(f == NULL)
		return 1;
	size_t i;
	for(i = 0; !feof(f) && i < s1; i++)
		m1[i] = fgetc(f);
	fclose(f);

	memcpy(m2, m1, s2);
	printf("%s\n", m2);
	free(m1);
	free(m2);
	return 0;
}

