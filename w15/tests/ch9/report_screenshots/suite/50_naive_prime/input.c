int prime(int n) {
    int d;
    if (n < 2) return 0;
    for (d = 2; d < n; d = d + 1)
        if (n % d == 0) return 0;
    return 1;
}
int main() {
    int n, count;
    count = 0;
    for (n = 1; n <= 20; n = n + 1) count = count + prime(n);
    printf("%d,%d,%d,%d,%d\n", prime(1), prime(2), prime(9), prime(19), count);
    return 0;
}
