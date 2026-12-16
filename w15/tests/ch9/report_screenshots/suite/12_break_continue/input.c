int main() {
    int i, sum;
    sum = 0;
    for (i = 1; i <= 10; i = i + 1) {
        if (i == 3)
            continue;
        if (i == 6)
            break;
        sum = sum + i;
    }
    printf("%d\n", sum);
    return 0;
}
