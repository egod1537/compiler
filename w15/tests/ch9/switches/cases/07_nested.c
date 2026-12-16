int main() {
    int result = 0;
    switch (2) {
    case 2:
        result = 10;
        switch (3) {
        case 2:
            result = 70;
            break;
        case 3:
            result = result + 4;
            break;
        default:
            result = 80;
        }
        result = result + 6;
        break;
    case 3:
        result = 90;
        break;
    }
    printf("%d\n", result);
    return 0;
}
