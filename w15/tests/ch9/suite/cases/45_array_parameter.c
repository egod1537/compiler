int sum(int *p, int n) {
    int i, s;
    s = 0;
    for (i = 0; i < n; i = i + 1) s = s + p[i];
    return s;
}
int main() {
    int a[5], i;
    for (i = 0; i < 5; i = i + 1) a[i] = i + 1;
    printf("%d\n", sum(a, 5));
    return 0;
}
