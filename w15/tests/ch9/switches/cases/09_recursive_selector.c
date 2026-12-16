int choose(int depth) {
    if (depth <= 0)
        return 0;
    switch (choose(depth - 1) + 1) {
    case 1:
        return 2;
    case 3:
        return 4;
    default:
        return 9;
    }
}

int main() {
    printf("%d,%d,%d\n", choose(1), choose(2), choose(3));
    return 0;
}
