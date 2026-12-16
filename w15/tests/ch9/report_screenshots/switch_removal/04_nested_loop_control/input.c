int main() {
    int outer = 0;
    int inner;
    int sum = 0;
    while (outer < 3) {
        outer = outer + 1;
        for (inner = 1; inner <= 5; inner = inner + 1) {
            if (inner == 2)
                continue;
            if (inner == 4)
                break;
            if (outer == 2)
                sum = sum + inner * 10;
            else
                sum = sum + inner;
        }
        if (outer == 2)
            continue;
        sum = sum + 100;
    }
    printf("%d,%d,%d\n", sum, outer, inner);
    return 0;
}
