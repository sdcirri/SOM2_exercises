#include <pthread.h>
#include <stdlib.h>
#include <stdio.h>

int m = 0;

void job(int n) {
	m += n;
}

int main(int argc, char **argv) {
	if(argc < 2) return 1;
	int n = atoi(argv[1]);
	pthread_t tid;
	pthread_create(&tid, 0, (void*(*)(void*))job, n);
	pthread_join(tid, NULL);
	printf("m = %d\n", m);
	return 0;
}

