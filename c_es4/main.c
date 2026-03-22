#include <stdlib.h>
#include <string.h>
#include <stdio.h>

size_t get_opstr(char **buf) {
	char ibuf;
	size_t n = 1;
	*buf = malloc(1);
	*buf[0] = 0;
	while((ibuf = fgetc(stdin)) != '\n') {
		*buf = realloc(*buf, ++n);
		strncat(*buf, &ibuf, 1);
	}
	return n;
}

void usage() {
	fprintf(stderr, "USAGE: n1 op n2, dove n1 e n2 sono reali e op uno tra +, -, *, /\n");
}

int main() {
	double n1, n2, res;
	char op, *opstr;
	printf("Inserisci l'operazione da svolgere: ");
	get_opstr(&opstr);
	if(sscanf(opstr, "%lf %c %lf", &n1, &op, &n2) < 3) {
		usage();
		return 1;
	}
	free(opstr);
	switch(op) {
		case '+':
			res = n1 + n2;
			break;
		case '-':
			res = n1 - n2;
			break;
		case '*':
			res = n1 * n2;
			break;
		case '/':
			res = n1 / n2;
			break;
		default:
			usage();
			return 1;
	}
	printf("%lf %c %lf = %lf\n", n1, op, n2, res);
	return 0;
}

