#include <pthread.h>
#include <unistd.h>
#include <stdint.h>
#include <stdio.h>

struct {
	int a;
	int b;
} test;

struct incrargs {
	int  *ptr;
	char *name;
};

void increment(struct incrargs *args) {
	for(uint8_t i = 0; i < 10; i++)
		++(*(args->ptr));
	sleep(2);
	printf("Valore finale di %s: %d\n", args->name, *(args->ptr));
}

int main() {
	struct incrargs incra = {&(test.a), "test.a"}, incrb = {&(test.b), "test.b"};
	pthread_t tida, tidb;
	pthread_create(&tida, 0, (void*(*)(void*))increment, (void*)&incra);
	pthread_create(&tidb, 0, (void*(*)(void*))increment, (void*)&incrb);
	pthread_join(tida, NULL);
	pthread_join(tidb, NULL);
	return 0;
}

