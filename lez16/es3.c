#include <pthread.h>
#include <stdio.h>

struct msg {
	int id;
	char *message;
};

void job(struct msg *message) {
	printf("%d: %s\n", message->id, message->message);
}

int main() {
	pthread_t tids[5];
	struct msg messages[] = {
		{0, "Ciao!"},
		{1, "Ciao ciaino ciaetto!"},
		{2, "Buongiorno"},
		{3, "Kalimera!"},
		{4, "Hello world!"}
	};
	for(size_t i = 0; i < 5; i++)
		pthread_create(&tids[i], 0, (void*(*)(void*))job, &messages[i]);
	for(size_t i = 0; i < 5; i++)
		pthread_join(tids[i], NULL);
	return 0;
}

