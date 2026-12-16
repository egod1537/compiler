struct Broken {
    struct Broken children[1];
    int tail;
} *p;

int main() {
    printf("%d\n", sizeof(p));
    return 0;
}
