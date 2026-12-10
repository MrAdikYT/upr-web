#include <stdio.h>
#include <stdlib.h>
#include <string.h>

int is_prime(int n) {
    if (n < 2) return 0;
    for (int d = 2; d * d <= n; d++) {
        if (n % d == 0) return 0;
    }
    return 1;
}

int main(void) {
    char line[101];
    fgets(line, sizeof(line), stdin);
    int a = atoi(strtok(line, " "));
    int b = atoi(strtok(NULL, " \n"));
    if (a > b) {
        printf("Invalid interval\n");
        return 1;
    }

    int count = 0;
    for (int i = a; i <= b; i++) {
        if (is_prime(i)) {
            if (count > 0) printf(", ");
            printf("%d", i);
            count++;
        }
    }

    if (count == 0) printf("No primes\n");
    else printf("\nCount: %d\n", count);
    return 0;
}
