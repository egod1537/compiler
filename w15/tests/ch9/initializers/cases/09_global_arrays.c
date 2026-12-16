int numbers[4] = {-1, 2 * 3};
char letters[3] = {'A', 'B'};
float values[3] = {1.5, -1.75};

int main() {
    printf("%d,%d,%d,%c,%c,%d,%f,%f,%f\n", numbers[0], numbers[1], numbers[3],
           letters[0], letters[1], letters[2], values[0], values[1], values[2]);
    return 0;
}
