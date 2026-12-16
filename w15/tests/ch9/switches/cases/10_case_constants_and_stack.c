enum Choice { THIRD = 3 };

int main() {
    int i, value;
    int total = 0;
    for (i = 0; i < 24000; i = i + 1) {
        if (i % 3 == 0)
            value = -2;
        else if (i % 3 == 1)
            value = 'A';
        else
            value = THIRD;
        switch (value) {
        case -2:
            total = total + 1;
            break;
        case 'A':
            total = total + 2;
            break;
        case THIRD:
            total = total + 3;
            break;
        default:
            total = total + 100;
        }
    }
    printf("%d\n", total);
    return 0;
}
