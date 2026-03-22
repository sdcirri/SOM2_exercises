#include <pthread.h>
#include <unistd.h>
#include <stdint.h>
#include <stdlib.h>
#include <stdio.h>

void job() {
	uint8_t i;
	for(i = 0; i < 20; i++) {
		printf("%hu ", i);
		fflush(stdout);
		sleep(1);
	}
	printf("\n");
}

int main() {
	pthread_t tid;
	printf("Attendo che il thread termini...\n");
	pthread_create(&tid, 0, job, NULL);
	pthread_join(tid, NULL);
	printf("Fatto!\n");
	return 0;
}

