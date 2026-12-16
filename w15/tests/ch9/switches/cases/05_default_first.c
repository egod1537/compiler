int pick(int value) {
    int result = 0;
    switch (value) {
    default:
        result = 90;
        break;
    case 2:
        result = 20;
        break;
    }
    return result;
}

int main() {
    printf("%d,%d\n", pick(2), pick(9));
    return 0;
}
