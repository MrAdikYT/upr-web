#include <stdio.h>

int is_prime(int n) {
    if (n < 2) return 0;
    for (int d = 2; d * d <= n; d++) {
        if (n % d == 0) return 0;
    }
    return 1;
}

int main(void) {
    int a, b;
    if (scanf("%d %d", &a, &b) != 2 || a > b) {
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
