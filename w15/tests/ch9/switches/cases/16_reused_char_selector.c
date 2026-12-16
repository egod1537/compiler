int leave_word() {
    int word = 256;
    return word;
}

int match_char() {
    char value = 'A';
    switch (value) {
    case 'A':
        return 20;
    default:
        return 90;
    }
}

int main() {
    int old, result;
    old = leave_word();
    result = match_char();
    printf("%d,%d\n", old, result);
    return 0;
}
