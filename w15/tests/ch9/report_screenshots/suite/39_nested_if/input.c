int classify(int x) {
    if (x > 0) {
        if (x % 2 == 0) return 1;
        else return 2;
    } else return 3;
}
int main() {
    printf("%d,%d,%d\n", classify(5), classify(-2), classify(8));
    return 0;
}
