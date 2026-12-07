struct s {
	int a;
} t;
int main() {
	if(t)
		t.a = 1;
	return t.a;
}
