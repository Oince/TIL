int fac(int n) {
	if(n == 1)
		return 1;
	else
		return n * fac(n-1);
}
int main() {
	int n;
	scanf("%d", &n);
	printf("fac: %d\n", fac(n));
	return 0;
}

