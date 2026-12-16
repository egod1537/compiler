int numbers[3] = {1, 4, 9};
int *middle = &numbers[1];
int *last = &numbers[0] + 2;
char *message = "hello";
int *empty = 0;

int main() {
    printf("%d,%d,%s,%d\n", *middle, *last, message, empty == 0);
    return 0;
}
