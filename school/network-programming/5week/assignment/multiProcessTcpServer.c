//20180344 허원재
#include <stdio.h>
#include <sys/socket.h>
#include <sys/types.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <string.h>
#include <errno.h>
#include <stdlib.h>
#include <unistd.h>
//헤더 파일 추가
#include <signal.h>
#include <sys/wait.h>

void errProc();
void errPrint();
void sigchld_handler(int sig);

//반환된 자식 프로세스의 정보를 담을 포인터
int *status;

int main(int argc, char **argv) {
	int srvSd, clntSd;
	struct sockaddr_in srvAddr, clntAddr;
	int clntAddrLen, readLen, strLen;
	char rBuff[BUFSIZ];
	pid_t pid;
	
	//SIGCHLD 시그널 발생시, sigchld_handler 호출
	signal(SIGCHLD, sigchld_handler);

	if(argc != 2) {
		printf("UsageL %s [port] \n", argv[0]);
		exit(1);
	}
	printf("Server start...\n");

	srvSd = socket(AF_INET, SOCK_STREAM, IPPROTO_TCP);
	if(srvSd == -1) errProc();

	memset(&srvAddr, 0, sizeof(srvAddr));
	srvAddr.sin_addr.s_addr = htonl(INADDR_ANY);
	srvAddr.sin_family = AF_INET;
	srvAddr.sin_port = htons(atoi(argv[1]));

	if(bind(srvSd, (struct sockaddr *)&srvAddr, sizeof(srvAddr)) == -1)
		errProc();
	if(listen(srvSd, 5) < 0) 
		errProc();
	clntAddrLen = sizeof(clntAddr);

	while(1) {
		clntSd = accept(srvSd, (struct sockaddr *)&clntAddr, &clntAddrLen);
		if(clntSd == -1) {
			errPrint();
			continue;
		}

		printf("client %s:%d is connected...\n", 
				inet_ntoa(clntAddr.sin_addr), 
				ntohs(clntAddr.sin_port));
		pid = fork();
		
		if(pid == 0) {
			close(srvSd);
			while(1) {
				readLen = recv(clntSd, rBuff, sizeof(rBuff) - 1, 0);
				if(readLen == 0) break;
				rBuff[readLen] = '\0';
				printf("Client(%d): %s\n", ntohs(clntAddr.sin_port), rBuff);
				send(clntSd, rBuff, strlen(rBuff), 0);
			}
			printf("Client(%d): is disconnected\n", ntohs(clntAddr.sin_port));
			close(clntSd);
			return 0;
		}
		else if(pid == -1) errProc("fork");
		else {
			close(clntSd);
		}
	}
	close(srvSd);
	return 0;
}

void errProc(const char *str) {
	fprintf(stderr, "%s: %s \n", str, strerror(errno));
	exit(1);
}

void errPrint(const char *str) {
	fprintf(stderr, "%s: %s \n", str, strerror(errno));
}

//SIG_CHLD 시그널 발생시 실행될 시그널 핸들러
void sigchld_handler(int sig) {
	//sig가 SIGCHLD 라면 wait() 호출
	if(sig == SIGCHLD) {
		wait(status);
	}
}


