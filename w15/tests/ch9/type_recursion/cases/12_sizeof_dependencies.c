struct Element;

struct Holder {
    int slots[sizeof(*(struct Element *)0)];
};

struct Element {
    int word;
};

struct Link {
    int slots[sizeof(struct Link *)];
    struct Link *next;
};

int main() {
    printf("%d,%d,%d,%d\n", sizeof(struct Holder), sizeof(struct Element),
           sizeof(struct Link), sizeof(struct Link *));
    return 0;
}
