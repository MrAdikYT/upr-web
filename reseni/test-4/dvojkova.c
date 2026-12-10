#include <stdio.h>
#include <stdlib.h>
#include <string.h>

void print_binary(int n) {
    if (n >= 2) print_binary(n / 2);
    putchar('0' + n % 2);
}

int digit_sum(int n) {
    int s = 0;
    while (n > 0) {
        s += n % 10;
        n /= 10;
    }
    return s;
}

int count_ones(int n) {
    int c = 0;
    while (n > 0) {
        c += n % 2;
        n /= 2;
    }
    return c;
}

int main(void) {
    char line[101];
    while (fgets(line, sizeof(line), stdin) != NULL) {
        for (char *tok = strtok(line, " \n"); tok != NULL; tok = strtok(NULL, " \n")) {
            int n = atoi(tok);
            if (n < 0) {
                printf("%d -> invalid\n", n);
                continue;
            }
            printf("%d -> ", n);
            print_binary(n);
            printf(" (digit sum %d, ones %d)\n", digit_sum(n), count_ones(n));
        }
    }
    return 0;
}
