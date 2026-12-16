int main() {
    int a, b, c, d, e;
    a = 5;
    b = a++;
    c = ++a;
    d = a--;
    e = --a;
    printf("%d,%d,%d,%d,%d\n", b, c, d, e, a);
    return 0;
}
