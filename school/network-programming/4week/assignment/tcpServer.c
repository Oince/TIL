#include <stdio.h>
#include <sys/socket.h>
#include <sys/types.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <string.h>
#include <stdlib.h>
#include <errno.h>

//port번호 설정
#define PORT 9000
void errProc(const char *);

int main() {
	int serverSd, clientSd, clientAddrLen, readLen;
	struct sockaddr_in serverAddr, clientAddr;
	//받은 데이터를 저장할 buffer
	char buff[BUFSIZ];

	//tcp 소켓 생성
	serverSd = socket(AF_INET, SOCK_STREAM, 0);
	if(serverSd == -1)
		errProc("socket");

	//서버 소켓의 주소 설정
	memset(&serverAddr, 0, sizeof(serverAddr));
	serverAddr.sin_family = AF_INET;
	serverAddr.sin_addr.s_addr = htonl(INADDR_ANY);
	serverAddr.sin_port = htons(PORT);

	//소켓과 소켓 주소를 연결함
	if(bind(serverSd, (struct sockaddr *)&serverAddr, sizeof(serverAddr)) == -1)
		errProc("bind");

	//listen 함수로 요청을 기다림
	if(listen(serverSd, 1) == -1)
		errProc("listen");

	clientAddrLen = sizeof(clientAddr);
	//요청이 오면 받은 소켓 주소 정보로 client 소켓 생성
	clientSd = accept(serverSd, (struct sockaddr *)&clientSd, &clientAddrLen); 
	if(clientSd == -1)
		errProc("accept");

	//client 소켓으로부터 데이터를 받아 buff에 저장
	readLen = recv(clientSd, buff, sizeof(buff), 0);
	if(readLen == -1)
		errProc("recv");

	buff[readLen] = '\0';
	//받은 데이터 출력
	printf("Client: %s\n", buff);

	//받은 데이터를 다시 client에게 보냄
	send(clientSd, buff, readLen, 0);

	//소켓을 닫음
	close(clientSd);
	close(serverSd);

	return 0;
}

void errProc(const char *str) {
	fprintf(stderr, "%s: %s\n", str, strerror(errno));
	exit(1);
}


