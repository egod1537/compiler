enum Number { A = 3, B };
int value = -7 + 3 * 5 + sizeof(int);
char letter = 'Z';
enum Number number = B;
int truncated = (int)3.75;
int width = sizeof(3.75);
int shifted = (3 << 2) + (9 % 7);

int main() {
    printf("%d,%c,%d,%d,%d,%d\n", value, letter, number, truncated, width, shifted);
    return 0;
}
