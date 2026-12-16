int main() {
    int a[3][3], i, j, sum;
    sum = 0;
    for (i = 0; i < 3; i = i + 1)
        for (j = 0; j < 3; j = j + 1)
            a[i][j] = i * 3 + j + 1;
    for (i = 0; i < 3; i = i + 1) sum = sum + a[i][i];
    printf("%d\n", sum);
    return 0;
}
