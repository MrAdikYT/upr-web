#include <stdio.h>
#include <ctype.h>

/* prida slovo delky length do histogramu */
void add_length(int *counts, int length) {
    if (length >= 10) counts[10]++;
    else if (length > 0) counts[length]++;
}

int main(void) {
    int counts[11] = {0};   /* index 1..9 = delka, 10 = 10 a vic */
    char line[101];

    while (fgets(line, sizeof(line), stdin) != NULL) {
        int length = 0;
        for (int i = 0; line[i] != '\0'; i++) {
            if (isalpha((unsigned char) line[i])) {
                length++;
            } else {
                add_length(counts, length);
                length = 0;
            }
        }
        add_length(counts, length);   /* radek bez \n na konci vstupu */
    }

    for (int i = 1; i <= 10; i++) {
        if (i < 10) printf(" %d:", i);
        else printf("10+:");
        if (counts[i] > 0) {
            putchar(' ');
            for (int j = 0; j < counts[i]; j++) putchar('#');
            printf(" (%d)", counts[i]);
        }
        putchar('\n');
    }
    return 0;
}
