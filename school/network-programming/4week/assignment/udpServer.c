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
	int sock, nRecv;
	char buff[BUFSIZ];
	struct sockaddr_in srcAddr, destAddr;
	socklen_t addrLen;

	//udp 소켓 생성
	sock = socket(AF_INET, SOCK_DGRAM, 0);
	if(sock == -1)
		errProc("socket");

	//소켓 주소 설정
	memset(&srcAddr, 0, sizeof(srcAddr));
	srcAddr.sin_family = AF_INET;
	srcAddr.sin_addr.s_addr = htonl(INADDR_ANY);
	srcAddr.sin_port = htons(PORT);

	//소켓 주소와 소켓을 연결
	if(bind(sock, (struct sockaddr *)&srcAddr, sizeof(srcAddr)) == -1)
		errProc("bind");
	addrLen = sizeof(destAddr);

	//데이터를 수신하여 buff에 저장하고 데이터를 전송한 client의 소켓 주소를 destAddr에 저장
	nRecv = recvfrom(sock, buff, BUFSIZ - 1, 0,
			(struct sockaddr *)&destAddr, &addrLen);
	if(nRecv == -1)
		errProc("recvfrom");
	buff[nRecv] = '\0';
	
	//받은 데이터 출력
	printf("Client: %s\n", buff);

	//sendto 함수로 destAddr에 저장된 주소에 데이터 전송
	sendto(sock, buff, nRecv, 0, (struct sockaddr *)&destAddr, addrLen);

	//소켓을 닫음
	close(sock);

	return 0;
}

void errProc(const char *str) {
	fprintf(stderr, "%s: %s \n", str, strerror(errno));
	exit(1);
}
