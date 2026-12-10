#include <stdio.h>
#include <stdlib.h>
#include <string.h>

char shift_char(char c, int shift) {
    if (c >= 'a' && c <= 'z') return (char) ('a' + (c - 'a' + shift) % 26);
    if (c >= 'A' && c <= 'Z') return (char) ('A' + (c - 'A' + shift) % 26);
    return c;
}

int main(int argc, char **argv) {
    int decode = 0;
    int have_shift = 0;
    int shift = 0;

    for (int i = 1; i < argc; i++) {
        if (strcmp(argv[i], "-d") == 0) {
            if (decode) {
                printf("Wrong parameters\n");
                return 1;
            }
            decode = 1;
        } else if (!have_shift) {
            shift = atoi(argv[i]);
            have_shift = 1;
        } else {
            printf("Wrong parameters\n");
            return 1;
        }
    }
    if (!have_shift) {
        printf("Wrong parameters\n");
        return 1;
    }

    if (decode) shift = -shift;
    shift = ((shift % 26) + 26) % 26;   /* rozsah 0..25 i pro zaporna cisla */

    char line[101];
    while (fgets(line, sizeof(line), stdin) != NULL) {
        for (int i = 0; line[i] != '\0'; i++) {
            line[i] = shift_char(line[i], shift);
        }
        printf("%s", line);
    }
    return 0;
}
