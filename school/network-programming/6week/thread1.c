#include <stdio.h>
#include <pthread.h>
#include <stdlib.h>

void *init_thread(void *parm) {
	int i;
	for(i = 0; i < 10; i++) {
		printf("counter: %d \n", i);
		sleep(1);
	}
	printf("thread is now terminated. \n");
}

int main() {
	pthread_t thread_id;

	if(pthread_create(&thread_id, NULL, init_thread, NULL) != 0) {
		fprintf(stderr, "PThread Creation error \n");
		exit(0);
	}

	sleep(5);
	printf("main function is terminated. \n");
	return 0;
}
