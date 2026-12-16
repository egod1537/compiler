struct Chain {
    struct Chain *next;
    int value;
};

int sum(struct Chain *p) {
    if (p == 0)
        return 0;
    return p->value + sum(p->next);
}

int main() {
    struct Chain first, second;
    first.next = &second;
    first.value = 5;
    second.next = 0;
    second.value = 7;
    printf("%d,%d\n", sizeof(struct Chain), sum(&first));
    return 0;
}
