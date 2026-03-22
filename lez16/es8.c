#include <pthread.h>
#include <unistd.h>
#include <stdlib.h>
#include <stdint.h>
#include <stdio.h>

struct {
	int a;
	int b;
	pthread_mutex_t mtx;
} test;

struct incrargs {
	int  *ptr;
	char *name;
};

void increment(int *ptr) {
	for(uint8_t i = 0; i < 10; i++)
		++(*ptr);
}

void increment_var(uint8_t var) {
	if(pthread_mutex_lock(&(test.mtx)) != 0) {
		perror("Errore in pthread_mutex_lock");
		exit(EXIT_FAILURE);
	}
	switch(var) {
		case 0:
			increment(&(test.a));
			break;
		case 1:
			increment(&(test.b));
			break;
		default:
			fprintf(stderr, "Parametro non valido per increment_var(0|1): %hu\n", var);
			exit(EXIT_FAILURE);
	}
	if(pthread_mutex_unlock(&(test.mtx)) != 0) {
		perror("Errore in pthread_mutex_unlock");
		exit(EXIT_FAILURE);
	}
	sleep(2);
	printf("Valore finale di %s: %d\n", (var ? "test.b" : "test.a"), (var ? test.b : test.a));
}

int main() {
	pthread_t tida, tidb;
	if(pthread_mutex_init(&(test.mtx), NULL) != 0) {
		perror("Errore in pthread_mutex_init");
		return EXIT_FAILURE;
	}
	pthread_create(&tida, 0, (void*(*)(void*))increment_var, (void*)0);
	pthread_create(&tidb, 0, (void*(*)(void*))increment_var, (void*)1);
	pthread_join(tida, NULL);
	pthread_join(tidb, NULL);
	return EXIT_SUCCESS;
}

