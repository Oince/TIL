#include <stdio.h>
#include "type.h"

extern A_NODE *root;
FILE *fout;

void initialize();
int yyparse();
void print_ast();
void semantic_analysis(A_NODE *);
void print_sem_ast();
void code_generation(A_NODE *);

int main() {
	if((fout = fopen("a.asm", "w")) == NULL) {
		printf("can not open output file: a.asm\n");
		exit(1);
	}
	initialize();
	yyparse();
	print_ast(root);
	semantic_analysis(root);
	print_sem_ast(root);
	code_generation(root);
	return 0;
}


