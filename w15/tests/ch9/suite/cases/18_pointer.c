int main() {
    int x;
    int *p;
    x = 5;
    p = &x;
    *p = 9;
    printf("%d\n", x);
    return 0;
}
