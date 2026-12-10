#include <stdio.h>
#include <ctype.h>

int main(void) {
    int counts[11] = {0};   /* index 1..9 = delka, 10 = 10 a vic */
    int length = 0;
    int c;

    while ((c = getchar()) != EOF) {
        if (isalpha(c)) {
            length++;
        } else if (length > 0) {
            counts[length >= 10 ? 10 : length]++;
            length = 0;
        }
    }
    if (length > 0) counts[length >= 10 ? 10 : length]++;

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
