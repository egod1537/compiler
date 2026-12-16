int main() {
    int a[5], i, j, t;
    a[0] = 5; a[1] = 1; a[2] = 4; a[3] = 2; a[4] = 3;
    for (i = 0; i < 4; i = i + 1)
        for (j = 0; j < 4 - i; j = j + 1)
            if (a[j] > a[j + 1]) {
                t = a[j]; a[j] = a[j + 1]; a[j + 1] = t;
            }
    printf("%d,%d,%d,%d,%d\n", a[0], a[1], a[2], a[3], a[4]);
    return 0;
}
