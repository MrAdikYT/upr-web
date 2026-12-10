#include <stdio.h>
#include <stdlib.h>
#include <ctype.h>

int main(void) {
    char line[102];

    if (fgets(line, sizeof(line), stdin) == NULL) {
        printf("Invalid input\n");
        return 1;
    }
    int n = atoi(line);
    if (n <= 0) {
        printf("Invalid input\n");
        return 1;
    }

    for (int r = 0; r < n; r++) {
        if (fgets(line, sizeof(line), stdin) == NULL) break;

        int words = 0;
        int i = 0;
        while (line[i] != '\0' && line[i] != '\n') {
            /* preskocit mezery pred slovem */
            while (line[i] == ' ') i++;
            if (line[i] == '\0' || line[i] == '\n') break;

            if (words > 0) putchar(' ');
            words++;

            /* prvni znak velky, zbytek maly */
            putchar(toupper((unsigned char) line[i]));
            i++;
            while (line[i] != ' ' && line[i] != '\0' && line[i] != '\n') {
                putchar(tolower((unsigned char) line[i]));
                i++;
            }
        }

        if (words > 0) putchar(' ');
        printf("[%d]\n", words);
    }
    return 0;
}
