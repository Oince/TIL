#include <stdio.h>
#include "type.h"

extern A_NODE *root;

void initialize();
int yyparse();
void print_ast();
void semantic_analysis(A_NODE *);
void print_sem_ast();

int main() {
	initialize();
	yyparse();
	print_ast(root);
	semantic_analysis(root);
	print_sem_ast(root);
	return 0;
}


