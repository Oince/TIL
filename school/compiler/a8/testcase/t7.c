int main() {
	int *p;
	int i;
	p = malloc(sizeof(int) * 5);
	for(i = 0; i < 5; i++) {
		p[i] = i;
	}
	
	for(i = 0; i < 5; i++)
		printf("%d ", p[i]);

	return 0;
}

