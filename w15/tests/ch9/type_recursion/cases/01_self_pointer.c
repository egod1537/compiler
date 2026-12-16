struct Link {
    int value;
    struct Link *next;
};

int main() {
    struct Link first, second;
    struct Link *p = &first;
    first.value = 4;
    first.next = &second;
    second.value = 7;
    printf("%d,%d,%d,%d\n", sizeof(struct Link), sizeof(p), p->value, p->next->value);
    return 0;
}
