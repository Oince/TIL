#include <stdio.h>
#include <sys/socket.h>
#include <sys/types.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <string.h>
#include <errno.h>
#include <stdlib.h>

//port 번호 설정
#define PORT 9000

void errProc(const char *);

int main() {
	int sock, readLen, nSent, nRecv;
	//보낼 데이터
	char buff[BUFSIZ] = "20180344 Heo Won Jae";
	struct sockaddr_in destAddr;
	socklen_t addrLen;

	//udp 소켓 생성
	sock = socket(AF_INET, SOCK_DGRAM, 0);

	//소켓 주소 설정
	memset(&destAddr, 0, sizeof(destAddr));
	destAddr.sin_family = AF_INET;
	destAddr.sin_addr.s_addr = inet_addr("127.0.0.1");
	destAddr.sin_port = htons(PORT);
	addrLen = sizeof(destAddr);

	//sendto 함수를 통해 목적지 소켓에 데이터 전송
	nSent = sendto(sock, buff, strlen(buff), 0, (struct sockaddr *)&destAddr, addrLen); 
	if(nSent == -1)
		errProc("write");
	//recvfrom 함수를 통해 데이터 수신
	nRecv = recvfrom(sock, buff, BUFSIZ - 1, 0, (struct sockaddr *)&destAddr, &addrLen);
	if(nRecv == -1)
		errProc("read");
	buff[nRecv] = '\0';
	//받은 데이터 출력
	printf("Server: %s\n", buff);
	//소켓 닫음
	close(sock);
	return 0;
}

void errProc(const char *str) {
	fprintf(stderr, "%s: %s \n", str, strerror(errno));
	exit(1);
}
