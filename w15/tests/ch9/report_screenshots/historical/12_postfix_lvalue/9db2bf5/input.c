int a[4] = {10, 20, 30, 40};
int calls;

int next() {
    int old = calls;
    calls = calls + 1;
    return old;
}

int *target() {
    return &a[next()];
}

int main() {
    int x, y;
    x = a[next()]++;
    y = (*target())--;
    printf("%d,%d,%d,%d,%d,%d,%d\n", x, y, calls, a[0], a[1], a[2], a[3]);
    return 0;
}
