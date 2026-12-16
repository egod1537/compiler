int global[2][2] = {{3}, {0}};

int main() {
    int local[2][2] = {5};
    printf("%d,%d,%d,%d,%d,%d\n", global[0][0], global[0][1], global[1][1],
           local[0][0], local[0][1], local[1][1]);
    return 0;
}
