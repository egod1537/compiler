int main() {
    int *p;
    p = (int *)malloc(4);
    *p = 19;
    printf("%d\n", *p);
    return 0;
}
