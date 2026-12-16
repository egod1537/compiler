struct BadArray {
    struct BadArray children[2];
    int tail;
};

int main() {
    printf("%d\n", sizeof(struct BadArray));
    return 0;
}
