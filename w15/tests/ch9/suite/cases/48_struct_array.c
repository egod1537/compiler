struct Point { int x; int y; };
int main() {
    struct Point p[2];
    p[0].x = 4; p[0].y = 6;
    p[1].x = 8; p[1].y = 12;
    printf("%d,%d,%d\n", p[0].x + p[0].y, p[1].x + p[1].y,
        p[0].x + p[0].y + p[1].x + p[1].y);
    return 0;
}
