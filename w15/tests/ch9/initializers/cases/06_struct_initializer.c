struct Cell {
    char tag;
    int value;
    int tail;
};

struct Cell global = {'G', 11};

int main() {
    struct Cell local = {'L', 22};
    printf("%c,%d,%d,%c,%d,%d\n", global.tag, global.value, global.tail,
           local.tag, local.value, local.tail);
    return 0;
}
