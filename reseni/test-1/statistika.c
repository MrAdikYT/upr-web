#include <stdio.h>

int main(void) {
    int n;
    if (scanf("%d", &n) != 1 || n <= 0) {
        printf("Invalid input\n");
        return 1;
    }

    int min = 0, max = 0, sum = 0, even = 0;
    for (int i = 0; i < n; i++) {
        int x;
        if (scanf("%d", &x) != 1) {
            printf("Invalid input\n");
            return 1;
        }
        if (i == 0 || x < min) min = x;
        if (i == 0 || x > max) max = x;
        sum += x;
        if (x % 2 == 0) even++;
    }

    printf("Min: %d\n", min);
    printf("Max: %d\n", max);
    printf("Sum: %d\n", sum);
    printf("Average: %.2f\n", (float) sum / n);
    printf("Even: %d\n", even);
    return 0;
}
