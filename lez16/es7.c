#include <pthread.h>
#include <stdlib.h>
#include <stdint.h>
#include <stdio.h>

pthread_mutex_t myglobal_mtx;
int myglobal;

void increment() {
	if(pthread_mutex_lock(&myglobal_mtx) != 0) {
		perror("Errore in pthread_mutex_unlock");
		exit(EXIT_FAILURE);
	}
	for(uint8_t i = 0; i < 10; i++)
		++myglobal;
	if(pthread_mutex_unlock(&myglobal_mtx) != 0) {
		perror("Errore in pthread_mutex_unlock");
		exit(EXIT_FAILURE);
	}
}

int main() {
	pthread_t tid;

	if(pthread_mutex_init(&myglobal_mtx, NULL) != 0) {
		perror("Errore in pthread_mutex_init");
		return EXIT_FAILURE;
	}

	pthread_create(&tid, 0, (void*(*)(void*))increment, NULL);
	increment();
	pthread_join(tid, NULL);
	printf("Risultato finale: %d\n", myglobal);
	return EXIT_SUCCESS;
}

