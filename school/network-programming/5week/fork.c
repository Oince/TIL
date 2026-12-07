#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/wait.h>

int main(int argc, char **argv) {
	int count = 0;
	int status;
	pid_t pid = fork();

	if(pid == 0) {
		printf("A child process is generated.\n");
		count = count + 1;
		printf("Child Process Count: %d \n", count);
		sleep(15);
		return 3;
	}
	else if(pid < 0) {
		printf("Fork Error\n");
		exit(5);
	}
	else {
		wait(&status);
		if(WIFEXITED(status)) {
			printf("Child process returns %d \n", WEXITSTATUS(status));
		}
		printf("This is a parent process.\n");
		printf("Parent Process count %d \n", count);
	}

	return 0;
}
