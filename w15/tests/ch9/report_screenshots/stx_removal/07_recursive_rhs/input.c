int compute(int n) {
    int local[2] = {11, 0};
    int other;
    if (n == 0)
        return (local[1] = other = 1);
    return (local[1] = other = compute(n - 1) + n) + local[0];
}

int main() {
    printf("%d,%d\n", compute(4), compute(2));
    return 0;
}
