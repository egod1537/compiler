int gcd(int a, int b) {
    int r;
    while (b != 0) {
        r = a % b; a = b; b = r;
    }
    return a;
}
int main() {
    printf("%d,%d,%d\n", gcd(48, 18), gcd(1071, 462), gcd(5, 0));
    return 0;
}
