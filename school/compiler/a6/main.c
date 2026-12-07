#include <stdio.h>
#include "type.h"

extern A_NODE *root;

void print_ast();
void initialize();
int yyparse();

int main() {
	initialize();
	yyparse();
	print_ast(root);
	printf("success!\n");
	return 0;
}


