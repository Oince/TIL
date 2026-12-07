int main() {
	int a, i;
	scanf("%d", &a);
	if(a < 1) {
		printf("a is less than 1.\n");
		return 1;
	}
	i = a;
	a = 0;
	while(i) {
		a = a + i;
		i--;
	}
	printf("sigma: %d\n", a);
	return 0;
}


