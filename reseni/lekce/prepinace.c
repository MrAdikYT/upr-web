#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

int main(int argc, char **argv)
{
    int upper = 0, reverse = 0, repeat = 1;
    int words = 0;

    /* 1. pruchod: prepinace, ostatni argumenty jen spocitame */
    for (int i = 1; i < argc; i++) {
        if (strcmp(argv[i], "-u") == 0) {
            upper = 1;
        } else if (strcmp(argv[i], "-r") == 0) {
            reverse = 1;
        } else if (strcmp(argv[i], "-n") == 0) {
            if (i + 1 >= argc) {
                printf("Wrong parameters\n");
                return 1;
            }
            char *end;
            long n = strtol(argv[i + 1], &end, 10);
            if (*argv[i + 1] == '\0' || *end != '\0' || n < 1 || n > 9) {
                printf("Wrong parameters\n");
                return 1;
            }
            repeat = (int) n;
            i++; /* hodnotu prepinace preskocime */
        } else if (argv[i][0] == '-') {
            printf("Wrong parameters\n");
            return 1;
        } else {
            words++;
        }
    }
    if (words == 0) {
        printf("Wrong parameters\n");
        return 1;
    }

    /* 2. pruchod: posbirame indexy slov */
    int idx[100];
    int k = 0;
    for (int i = 1; i < argc && k < 100; i++) {
        if (strcmp(argv[i], "-n") == 0) {
            i++;
        } else if (argv[i][0] != '-') {
            idx[k++] = i;
        }
    }

    for (int line = 0; line < repeat; line++) {
        for (int j = 0; j < k; j++) {
            const char *w = argv[idx[reverse ? k - 1 - j : j]];
            if (j > 0) {
                putchar(' ');
            }
            for (int c = 0; w[c] != '\0'; c++) {
                putchar(upper ? toupper((unsigned char) w[c]) : w[c]);
            }
        }
        putchar('\n');
    }
    return 0;
}
