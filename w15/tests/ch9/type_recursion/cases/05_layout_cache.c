enum Count { FIRST = 2, SECOND };

struct Layout {
    char code;
    int value;
    int elements[2];
};

union Storage {
    char byte;
    int word;
};

int inferred[] = {4, 7, 9};
int grid[2][SECOND];

int main() {
    struct Layout item;
    union Storage *storage;
    printf("%d,%d,%d,%d,%d,%d,%d,%d\n", sizeof(item), sizeof(union Storage),
           sizeof(storage), sizeof(enum Count), sizeof(inferred), sizeof(grid),
           SECOND, inferred[2]);
    return 0;
}
