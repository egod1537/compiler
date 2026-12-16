int main() {
    int result = 0;
    switch (9) {
    case 1:
        result = 11;
        break;
    case 2:
        result = 22;
        break;
    default:
        result = 77;
        break;
    }
    printf("%d\n", result);
    return 0;
}
