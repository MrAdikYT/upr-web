#include <stdio.h>
#include <ctype.h>

int main(void) {
    int letters = 0, digits = 0, spaces = 0, lines = 0, other = 0;
    int freq[26] = {0};
    char line[101];

    while (fgets(line, sizeof(line), stdin) != NULL) {
        for (int i = 0; line[i] != '\0'; i++) {
            unsigned char c = (unsigned char) line[i];
            if (isalpha(c)) {
                letters++;
                freq[tolower(c) - 'a']++;
            } else if (isdigit(c)) {
                digits++;
            } else if (c == ' ') {
                spaces++;
            } else if (c == '\n') {
                lines++;
            } else {
                other++;
            }
        }
    }

    printf("Letters: %d\n", letters);
    printf("Digits: %d\n", digits);
    printf("Spaces: %d\n", spaces);
    printf("Lines: %d\n", lines);
    printf("Other: %d\n", other);

    int best = -1;
    for (int i = 0; i < 26; i++) {
        if (freq[i] > 0 && (best == -1 || freq[i] > freq[best])) best = i;
    }
    if (best == -1) printf("Most common: -\n");
    else printf("Most common: %c (%dx)\n", 'a' + best, freq[best]);
    return 0;
}
