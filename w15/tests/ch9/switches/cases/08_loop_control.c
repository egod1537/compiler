int main() {
    int i;
    int sum = 0;
    for (i = 1; i <= 6; i = i + 1) {
        switch (i) {
        case 2:
            continue;
        case 4:
            sum = sum + 4;
            break;
        case 5:
            break;
        default:
            sum = sum + i;
        }
        sum = sum + 10;
    }
    printf("%d,%d\n", sum, i);
    return 0;
}
