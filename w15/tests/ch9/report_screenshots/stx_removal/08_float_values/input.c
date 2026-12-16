int main() {
    float x;
    float assigned, prefix, postfix;
    assigned = (x = 1.5);
    prefix = ++x;
    postfix = x--;
    printf("%f,%f,%f,%f\n", assigned, prefix, postfix, x);
    return 0;
}
