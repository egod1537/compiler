int main() {
    int a, b, c, d;
    a = b = c = 7;
    d = (a = 9) + 0;
    printf("%d,%d,%d,%d\n", b, c, a - 2, d);
    return 0;
}
