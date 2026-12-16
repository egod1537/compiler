int x;
int f(int a) {
    int x;
    x = a + 1;
    return x;
}
int main() {
    x = 2;
    printf("%d,%d\n", f(4), x);
    return 0;
}
