#include <stdio.h>
#include <stdlib.h>

enum Token {
	NIL, 
	PLUS, 
	STAR, 
	NUMBER, 
	LPAREN, 
	RPAREN, 
	END
} token;

void error();
void get_token();
void expression();
void term();
void factor();

void error() {
	printf("error\n");
	exit(1);
}

char ch = ' ';
void get_token() {
	if (token != NUMBER) 
		ch = getchar();

	while(ch == ' ' || ch == '\n') 
		ch = getchar();

	if (ch == '+')
		token = PLUS;
	else if (ch == '*')
		token = STAR;
	else if ('0' <= ch && ch <= '9') {
		if (token == NUMBER) 
			error();
		token = NUMBER;
		do {
			ch = getchar();
		}
		while ('0' <= ch && ch <= '9'); 
	}
	else if (ch == '(')
		token = LPAREN;
	else if (ch == ')')
		token = RPAREN;
	else if (ch == EOF)
		token = END;
	else 
		error();
}

void expression() {
	term();
	while (token == PLUS) {
		get_token();
		term();
	}
}

void term() {
	factor();
	while (token == STAR) {
		get_token();
		factor();
	}
}

void factor() {
	if (token == NUMBER)
		get_token();
	else if (token == LPAREN) {
		get_token();
		expression();
		if (token == RPAREN)
			get_token();
		else 
			error();
	}
	else
		error();
}

int main() {
	get_token();
	expression();
	if(token != END) 
		error();
	else 
		printf("good\n");
	return 0;
}
