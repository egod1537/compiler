struct Pair {
    int x;
    int y;
};

int main() {
    struct Pair data;
    struct Pair *p = &data;
    int a, b;
    a = (data.x = 7);
    p->y = 11;
    b = ++p->y;
    printf("%d,%d,%d\n", a, b, data.y);
    return 0;
}
