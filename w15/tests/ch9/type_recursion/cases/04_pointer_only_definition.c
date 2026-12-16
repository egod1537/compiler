struct Item {
    int tag;
    int values[2];
} *p;

int main() {
    printf("%d,%d\n", sizeof(p), sizeof(*p));
    return 0;
}
