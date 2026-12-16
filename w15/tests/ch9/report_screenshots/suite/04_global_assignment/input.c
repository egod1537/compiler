int g;

void set_global() {
    g = 11;
}

int main() {
    set_global();
    printf("%d\n", g);
    return 0;
}
