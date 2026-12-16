int calls;

int index() {
    calls = calls + 1;
    return 1;
}

int rhs() {
    calls = calls + 10;
    return 42;
}

int main() {
    int a[3] = {1, 2, 3};
    int result;
    result = (a[index()] = rhs());
    printf("%d,%d,%d,%d,%d\n", result, a[1], calls, a[0], a[2]);
    return 0;
}
