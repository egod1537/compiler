float positive = 1.5 + 2.25;
float negative = -2.25;
float small = 1.0 / 100000000.0;

int main() {
    int above_zero;
    if (small > 0.0)
        above_zero = 1;
    else
        above_zero = 0;
    printf("%f,%f,%d\n", positive, negative, above_zero);
    return 0;
}
