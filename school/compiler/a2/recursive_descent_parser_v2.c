#include <stdio.h>
#include <stdlib.h>
#include <ctype.h>

enum Token {
	NIL, 
	PLUS, 
	STAR, 
	MINUS,
	SLASH,
	NUMBER, 
	LPAREN, 
	RPAREN, 
	END
} token;

typedef enum {INT, FLT} kind;

struct number {
	kind t;
	union {int i; float f;} val;
}num;

void error(int);
void warning(int);
void get_token();
struct number expression();
struct number term();
struct number factor();

char ch = ' ';

void get_token() {
	while(ch == ' ' || ch == '\n') 
		ch = getchar();

	if (ch == '+') {
		token = PLUS;
		ch = getchar();
	}
	else if (ch == '*') {
		token = STAR;
		ch = getchar();
	}
	else if (ch == '-') {
		token = MINUS;
		ch = getchar();
	}	
	else if (ch == '/') {
		token = SLASH;
		ch = getchar();
	}
	else if (isdigit(ch) || ch == '.') {
		int i = 0;
		token = NUMBER;

		//.앞의 정수 부분 처리
		while(isdigit(ch)) {
			i = i * 10 + (ch - '0');
			ch = getchar();
		}

		//'.'이 나오면 실수
		//실수 부분 처리
		if (ch == '.') {
			float f = 0;
			int count = 0;

			ch = getchar();
			while (isdigit(ch)) {
				f = f * 10 + (ch - '0');
				count++;
				ch = getchar();
			}

			while(count--) {
				f = f / 10;
			}
			num.t = FLT;
			num.val.f = i + f;
		}
		//'.'이 없으면 정수 취급
		else {
			num.t = INT;
			num.val.i = i;
		}
	}
	else if (ch == '(') {
		token = LPAREN;
		ch = getchar();
	}
	else if (ch == ')') {
		token = RPAREN;
		ch = getchar();
	}
	else if (ch == EOF) {
		token = END;
	}
	else 
		error(4);
}

struct number expression() {
	struct number result = term();
	struct number term_result;
	char op;

	while (token == PLUS || token == MINUS) {
		if (token == PLUS)
			op = '+';
		else
			op = '-';
		get_token();
		term_result = term();
		if (result.t == INT && term_result.t == INT) {
			if (op == '+') 
				result.val.i += term_result.val.i;
			else 
				result.val.i -= term_result.val.i;
		}
		else if (result.t == INT && term_result.t == FLT) {
			warning(1);
			result.t = FLT;
			if (op == '+')
				result.val.f = result.val.i + term_result.val.f;
			else 
				result.val.f = result.val.i - term_result.val.f;
		}
		else if (result.t == FLT && term_result.t == INT) {
			warning(1);
			if (op == '+')
				result.val.f += term_result.val.i;
			else
				result.val.f -= term_result.val.i;
		}
		else {
			if (op == '+')
				result.val.f += term_result.val.f;
			else
				result.val.f -= term_result.val.f;
		}
	}

	return result;
}

struct number term() {
	struct number result = factor();
	struct number factor_result;
	char op;

	while (token == STAR || token == SLASH) {
		if (token == STAR)
			op = '*';
		else
			op = '/';
		get_token();
		factor_result = factor();
		if (result.t == INT && factor_result.t == INT) {
			if (op == '*')
				result.val.i *= factor_result.val.i;
			else
				result.val.i /= factor_result.val.i;
		}
		else if (result.t == INT && factor_result.t == FLT) {
			warning(1);
			result.t = FLT;
			if (op == '*')
				result.val.f = result.val.i * factor_result.val.f;
			else
				result.val.f = result.val.i / factor_result.val.f;
		}
		else if (result.t == FLT && factor_result.t == INT) {
			warning(1);
			if (op == '*')
				result.val.f *= factor_result.val.i;
			else
				result.val.f /= factor_result.val.i;
		}
		else {
			if (op == '*')
				result.val.f *= factor_result.val.f;
			else
				result.val.f /= factor_result.val.f;
		}
	}

	return result;
}

struct number factor() {
	struct number result;

	if (token == NUMBER) {
		result = num;
		get_token();
	}
	else if (token == LPAREN) {
		get_token();
		result = expression();
		if (token == RPAREN)
			get_token();
		else 
			error(2);
	}
	else
		error(1);

	return result;
}

void error(int i) {
	switch(i) {
		case 1: printf("error: number or '(' expected\n"); break;
		case 2: printf("error: ')' expected\n"); break;
		case 3: printf("error: EOF expected\n"); break;
		case 4: printf("error: unknown token '%c'\n", ch); break;
	}
	exit(1);
}

void warning(int i) {
	switch (i) {
		case 1: printf("warning: operation of int and float\n");
	}
}

int main() {
	get_token();
	struct number result = expression();
	if(token != END) 
		error(3);
	else {
		if (result.t == INT) {
			printf("result: %d\n", result.val.i);
		}
		else {
			printf("result: %f\n", result.val.f);
		}
	}
	return 0;
}
