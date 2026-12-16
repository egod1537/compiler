int main() {
    int value = 2;
    int result = 0;
    switch (value++) {
    case 0:
        result = 5;
        break;
    case 1:
        result = 10;
        break;
    case 2:
        result = 20;
        break;
    default:
        result = 90;
    }
    printf("%d,%d\n", result, value);
    return 0;
}
