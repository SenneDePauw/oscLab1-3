
#include <stdio.h>

int main(int argc, char **argv) {
    if (argc < 2) {
        printf("Geen argument voor %s\n", argv[0]);
        return 1;
    }

    switch (argv[1][0]) {
        case 'i':
            printf("Size of int: %zu\n", sizeof(int));
            break;
        case 'c':
            printf("Size of char: %zu\n", sizeof(char));
            break;
        case 'l':
            printf("Size of long: %zu\n", sizeof(long));
            break;
        default:
            printf("Not in list\n");
            break;
    }
    return 0;
}

