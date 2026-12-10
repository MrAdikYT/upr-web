#include <stdio.h>
#include <stdlib.h>
#include <string.h>

int main(void) {
    char line[101];

    fgets(line, sizeof(line), stdin);
    int n = atoi(line);
    if (n <= 0) {
        printf("Invalid input\n");
        return 1;
    }

    fgets(line, sizeof(line), stdin);
    int min = 0, max = 0, sum = 0, even = 0;
    char *tok = strtok(line, " \n");
    for (int i = 0; i < n; i++) {
        if (tok == NULL) {
            printf("Invalid input\n");
            return 1;
        }
        int x = atoi(tok);
        if (i == 0 || x < min) min = x;
        if (i == 0 || x > max) max = x;
        sum += x;
        if (x % 2 == 0) even++;
        tok = strtok(NULL, " \n");
    }

    printf("Min: %d\n", min);
    printf("Max: %d\n", max);
    printf("Sum: %d\n", sum);
    printf("Average: %.2f\n", (float) sum / n);
    printf("Even: %d\n", even);
    return 0;
}
