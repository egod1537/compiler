struct BadSize {
    int slots[sizeof(struct BadSize)];
};

int main() {
    return 0;
}
