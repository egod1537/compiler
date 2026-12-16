int via_if(int x) {
    int result = 0;
    switch (x) {
        if (0) {
        case 1:
            result = 11;
            break;
        } else {
        case 2:
            result = 22;
            break;
        }
    default:
        result = 99;
    }
    return result;
}

int via_while(int x) {
    int i = 0;
    int result = 0;
    switch (x) {
        while (i < 2) {
        case 3:
            result = result + 3;
            i = i + 1;
            if (i == 1)
                continue;
            break;
        }
        result = result + 10;
        break;
    default:
        result = 99;
    }
    return result;
}

int via_do(int x) {
    int i = 0;
    int result = 0;
    switch (x) {
        do {
        case 4:
            result = result + 4;
            i = i + 1;
        } while (i < 2);
        result = result + 10;
        break;
    default:
        result = 99;
    }
    return result;
}

int via_for(int x) {
    int i = 0;
    int result = 0;
    switch (x) {
        for (i = 88; i < 2; i = i + 1) {
        case 5:
            result = result + 5;
            if (i == 0)
                continue;
            break;
        }
        result = result + 10;
        break;
    default:
        result = 99;
    }
    return result;
}

int main() {
    printf("%d,%d,%d,%d,%d\n", via_if(1), via_if(2), via_while(3), via_do(4), via_for(5));
    return 0;
}
