int main() {
    int value, result;
    value = 2;
    result = 0;
    switch (value) {
    case 1:
        result = 10;
        break;
    case 2:
        result = 20;
        break;
    default:
        result = 30;
    }
    printf("%d\n", result);
    return 0;
}
