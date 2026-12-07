struct s {
	int a;
	float b;
} st;

int main() {
	int x;
	float y;
	struct s *p = malloc(sizeof(struct s));

	st.a = 1;
	p->b = 1.1;
	x = st.a;
	y = p->b;
	return 0;
}

