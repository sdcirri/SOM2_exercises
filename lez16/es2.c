#include <pthread.h>
#include <stdio.h>

void job(int id) {
	printf("Hello World sono il thread %d\n", id);
}

int main() {
	pthread_t tids[5];
	for(size_t i = 0; i < 5; i++)
		pthread_create(&tids[i], 0, job, i);
	for(size_t i = 0; i < 5; i++)
		pthread_join(tids[i], NULL);
	return 0;
}

