int main() {
    int i, product;
    product = 1;
    for (i = 1; i <= 4; i = i + 1)
        product = product * i;
    printf("%d\n", product);
    return 0;
}
