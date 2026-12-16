int main() {
    char a, b, assigned, prefix, postfix;
    assigned = (a = b = 'A');
    prefix = ++a;
    postfix = a--;
    printf("%c,%c,%c,%c,%c\n", assigned, prefix, postfix, a, b);
    return 0;
}
