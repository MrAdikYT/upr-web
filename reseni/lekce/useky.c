#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX 100

/* Projde prvky od from do to (vcetne) a vysledky zapise pres ukazatele. */
void range_stats(const int *from, const int *to, int *min, int *max, int *sum)
{
    *min = *from;
    *max = *from;
    *sum = 0;
    for (const int *p = from; p <= to; p++) {
        if (*p < *min) *min = *p;
        if (*p > *max) *max = *p;
        *sum += *p;
    }
}

/* Prevede cely retezec na int, vrati 1 pri uspechu. */
int parse_int(const char *s, int *out)
{
    char *end;
    long n = strtol(s, &end, 10);
    if (end == s || *end != '\0') {
        return 0;
    }
    *out = (int) n;
    return 1;
}

int main(void)
{
    int data[MAX];
    int n = 0;
    char line[502];

    if (fgets(line, sizeof(line), stdin) == NULL) {
        return 0;
    }
    for (char *t = strtok(line, " \n"); t != NULL && n < MAX; t = strtok(NULL, " \n")) {
        parse_int(t, &data[n]);
        n++;
    }

    while (fgets(line, sizeof(line), stdin) != NULL) {
        char *as = strtok(line, " \n");
        char *bs = strtok(NULL, " \n");
        int a, b;
        if (as == NULL || bs == NULL || strtok(NULL, " \n") != NULL
            || !parse_int(as, &a) || !parse_int(bs, &b)
            || a < 0 || b >= n || a > b) {
            printf("Invalid range\n");
            continue;
        }
        int min, max, sum;
        range_stats(data + a, data + b, &min, &max, &sum);
        printf("[%d..%d] min %d, max %d, sum %d\n", a, b, min, max, sum);
    }
    return 0;
}
