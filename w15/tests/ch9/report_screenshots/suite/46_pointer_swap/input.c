void swap(int *a, int *b) {
    int t;
    t = *a; *a = *b; *b = t;
}
int main() {
    int a, b;
    a = 4; b = 9;
    swap(&a, &b);
    printf("%d,%d\n", a, b);
    return 0;
}
