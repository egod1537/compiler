int guard = 11;
char value = 'Q';
char *message = "layout";

int main() {
    int result = 0;
    switch (value) {
    case 'P':
        result = 10;
        break;
    case 'Q':
        result = 20;
        break;
    default:
        result = 90;
    }
    printf("%d,%d,%s\n", result, guard, message);
    return 0;
}
