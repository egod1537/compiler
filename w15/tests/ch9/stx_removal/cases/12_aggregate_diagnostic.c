struct Pair {
    int x;
    int y;
};

int main() {
    struct Pair a = {1, 2};
    struct Pair b = {3, 4};
    a = b;
    return 0;
}
