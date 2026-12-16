struct S {
    int x;
    int y;
};

int main() {
    struct S s;
    s.x = 3;
    s.y = 4;
    printf("%d\n", s.x + s.y);
    return 0;
}
