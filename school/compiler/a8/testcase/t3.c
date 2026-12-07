int main() {
	int num, i;
	scanf("%d", &num);
	for(i = 0; i < num; i++) {
		int j;
		for(j = 0; j < num; j++) {
			printf("*");
		}
		printf("\n");
	}
	return 0;
}
