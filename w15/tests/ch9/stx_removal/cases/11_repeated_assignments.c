int main() {
    int i;
    int value = 0;
    int result = 0;
    for (i = 0; i < 24000; i = i + 1)
        result = (value = value + 1);
    printf("%d,%d\n", result, value);
    return 0;
}
