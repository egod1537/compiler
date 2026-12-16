struct Left;
struct Right;

struct Left {
    struct Right peers[1];
    int a;
};

struct Right {
    struct Left peers[2];
    int b;
};

int main() {
    printf("%d,%d\n", sizeof(struct Left), sizeof(struct Right));
    return 0;
}
