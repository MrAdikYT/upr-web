#include <stdio.h>
#include <stdlib.h>
#include <string.h>

int main(void)
{
    char **lines = NULL;
    int count = 0;
    int capacity = 0;
    char buffer[102];

    while (fgets(buffer, sizeof(buffer), stdin) != NULL) {
        buffer[strcspn(buffer, "\n")] = '\0';

        if (count == capacity) {
            capacity = capacity == 0 ? 4 : capacity * 2;
            char **tmp = realloc(lines, capacity * sizeof(char *));
            if (tmp == NULL) {
                break;
            }
            lines = tmp;
        }

        lines[count] = malloc(strlen(buffer) + 1);
        if (lines[count] == NULL) {
            break;
        }
        strcpy(lines[count], buffer);
        count++;
    }

    int longest = -1;
    for (int i = count - 1; i >= 0; i--) {
        printf("%s\n", lines[i]);
        if (longest < 0 || strlen(lines[i]) >= strlen(lines[longest])) {
            longest = i;
        }
    }

    printf("Lines: %d\n", count);
    if (count > 0) {
        printf("Longest: %d (%d chars)\n", longest + 1, (int) strlen(lines[longest]));
    }

    for (int i = 0; i < count; i++) {
        free(lines[i]);
    }
    free(lines);
    return 0;
}
