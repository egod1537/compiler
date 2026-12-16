int add(int a, int b) { return a + b; }
int mul(int a, int b) { return a * b; }
int main() {
    printf("%d\n", mul(add(1, 2), add(3, 4)));
    return 0;
}
