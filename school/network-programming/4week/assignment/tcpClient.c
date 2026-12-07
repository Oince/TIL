#include <stdio.h>
#include <sys/socket.h>
#include <sys/types.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <string.h>
#include <stdlib.h>
#include <errno.h>

//port 번호 설정
#define PORT 9000

void errProc(const char *);

int main() {
	int clientSd;
	struct sockaddr_in clientAddr;
	int clientAddrLen, readLen;
	//보낼 데이터
	char buff[BUFSIZ] = "20180344 Heo Won Jae";

	//tcp 소켓 생성
	clientSd = socket(AF_INET, SOCK_STREAM, 0);
	if(clientSd == -1)
		errProc("socket");

	//소켓 주소 설정
	memset(&clientAddr, 0, sizeof(clientAddr));
	clientAddr.sin_family = AF_INET;
	//IP주소를 127.0.0.1 로 설정 
	clientAddr.sin_addr.s_addr = inet_addr("127.0.0.1");
	clientAddr.sin_port = htons(PORT);

	//서버의 소켓과 연결설정
	if(connect(clientSd, (struct sockaddr *)&clientAddr, sizeof(clientAddr)) == -1) {
		close(clientSd);
		errProc("connect");
	}

	//데이터 전송
	send(clientSd, buff, strlen(buff), 0);
	
	//받아온 데이터를 buff에 저장
	readLen = recv(clientSd, buff, sizeof(buff) - 1, 0);
	if(readLen == -1)
		errProc("recv");
	buff[readLen] = '\0';
	//받아온 데이터 출력
	printf("Server: %s\n", buff);
	//소켓을 닫음
	close(clientSd);
	return 0;
}

void errProc(const char *str) {
	fprintf(stderr, "%s: %s\n", str, strerror(errno));
	exit(1);
}

