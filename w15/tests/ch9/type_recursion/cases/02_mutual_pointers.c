struct Left;
struct Right;

struct Left {
    struct Right *right;
    int value;
};

struct Right {
    struct Left *left;
    int value;
    int spare;
};

int main() {
    struct Left left;
    struct Right right;
    left.right = &right;
    left.value = 3;
    right.left = &left;
    right.value = 9;
    printf("%d,%d,%d,%d\n", sizeof(struct Left), sizeof(struct Right),
           left.right->value, right.left->value);
    return 0;
}
