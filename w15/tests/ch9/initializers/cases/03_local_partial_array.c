int sum(int fill) {
    int a[4] = {4};
    if (fill) {
        a[1] = 7;
        a[2] = 8;
        a[3] = 9;
    }
    return a[0] + a[1] + a[2] + a[3];
}

int main() {
    int first, second;
    first = sum(1);
    second = sum(0);
    printf("%d,%d\n", first, second);
    return 0;
}
