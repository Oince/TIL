void swap(int *p, int *q) {
	int tmp;
	tmp = *p;
	*p = *q;
	*q = tmp;
}
int main() {
	int a, b;
	int *p, *q;
	a = 1;
	b = 2;
	p = &a;
	q = &b;
	printf("before swap, a: %d, b: %d\n", a, b);
	swap(p, q);
	printf("after swap, a: %d, b: %d\n", a, b);
	return 0;
}
