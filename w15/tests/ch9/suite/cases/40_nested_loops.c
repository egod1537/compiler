int main() {
    int i, j, sum;
    sum = 0;
    for (i = 1; i <= 3; i = i + 1)
        for (j = 1; j <= 3; j = j + 1)
            sum = sum + i * j;
    printf("%d\n", sum);
    return 0;
}
