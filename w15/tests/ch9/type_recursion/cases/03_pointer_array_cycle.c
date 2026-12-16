struct Owner;
struct Child;

struct Owner {
    struct Child *child;
    int value;
};

struct Child {
    struct Owner entries[2];
    int tail;
};

int main() {
    struct Child data;
    data.entries[1].value = 23;
    data.tail = 5;
    printf("%d,%d,%d,%d\n", sizeof(struct Owner), sizeof(struct Child),
           sizeof(data.entries), data.entries[1].value);
    return 0;
}
