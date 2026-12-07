int main() {
	float c;
	printf("섭씨 온도 입력: ");
	scanf("%f", &c);
	printf("%f c = %f F\n", c, (float)9 / 5 * c + 32);
	return 0;
}
