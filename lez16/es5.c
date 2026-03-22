#include <pthread.h>
#include <stdint.h>
#include <stdio.h>

int myglobal;

void increment() {
	for(uint8_t i = 0; i < 10; i++)
		++myglobal;
}

int main() {
	pthread_t tid;
	pthread_create(&tid, 0, (void*(*)(void*))increment, NULL);
	increment();
	pthread_join(tid, NULL);
	printf("Risultato finale: %d\n", myglobal);
	return 0;
}

