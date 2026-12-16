int main() {
    int i, j;
    i = 0; j = 0;
    while (i < 0) i = i + 1;
    do { j = j + 1; } while (j < 0);
    printf("%d,%d\n", i, j);
    return 0;
}
