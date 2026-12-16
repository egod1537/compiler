int main() {
    int a[4] = {10, 22, 30, 40};
    int *p, *first, *second, *third, *fourth;
    p = &a[1];
    first = ++p;
    second = --p;
    third = p++;
    fourth = p--;
    *first = 33;
    printf("%d,%d,%d,%d,%d\n", *first, *second, *third, *fourth, *p);
    return 0;
}
