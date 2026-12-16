int main() {
    int steps = 0;
    int sum = 0;
    do {
        steps = steps + 1;
        if (steps == 1)
            continue;
        if (steps == 4)
            break;
        sum = sum + steps;
    } while (steps < 5);
    printf("%d,%d\n", sum, steps);
    return 0;
}
