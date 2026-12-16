int value = 20;
int calls;

int *target() {
    calls = calls + 1;
    return &value;
}

int main() {
    int a[2] = {10, 30};
    int i = 0;
    int x, y;
    x = ++a[i++];
    y = --*target();
    printf("%d,%d,%d,%d,%d,%d\n", x, y, i, calls, a[0], value);
    return 0;
}
