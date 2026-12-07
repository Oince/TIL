int main() {
	int a,b = 1;
	int *p = &a;

	b = a++ - --a + !a - -a + sizeof(a);
	b = (float)a;
	b = a * (*p) / b % a;
	b = a > b && a <= b || a>= b;
	b = a != b;
	return b;
}
