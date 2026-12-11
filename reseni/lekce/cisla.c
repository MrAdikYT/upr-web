#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct {
    int *data;
    int size;
    int capacity;
} Vector;

int push(Vector *v, int value)
{
    if (v->size == v->capacity) {
        int new_capacity = v->capacity == 0 ? 4 : v->capacity * 2;
        int *tmp = realloc(v->data, new_capacity * sizeof(int));
        if (tmp == NULL) {
            return 0;
        }
        v->data = tmp;
        v->capacity = new_capacity;
    }
    v->data[v->size++] = value;
    return 1;
}

int compare(const void *a, const void *b)
{
    int x = *(const int *) a;
    int y = *(const int *) b;
    return (x > y) - (x < y);
}

int main(void)
{
    Vector v = { NULL, 0, 0 };
    char line[101];
    int invalid = 0;

    while (fgets(line, sizeof(line), stdin) != NULL) {
        for (char *t = strtok(line, " \n"); t != NULL; t = strtok(NULL, " \n")) {
            char *end;
            long n = strtol(t, &end, 10);
            if (*end != '\0') {
                invalid++;
                continue;
            }
            push(&v, (int) n);
        }
    }

    if (v.size == 0) {
        printf("No numbers\n");
    } else {
        long long sum = 0;
        for (int i = 0; i < v.size; i++) {
            sum += v.data[i];
        }
        double avg = (double) sum / v.size;

        printf("Count: %d\n", v.size);
        printf("Average: %.2f\n", avg);
        printf("Above average:");
        for (int i = 0; i < v.size; i++) {
            if (v.data[i] > avg) {
                printf(" %d", v.data[i]);
            }
        }
        printf("\n");

        qsort(v.data, v.size, sizeof(int), compare);
        if (v.size % 2 == 1) {
            printf("Median: %.1f\n", (double) v.data[v.size / 2]);
        } else {
            printf("Median: %.1f\n", (v.data[v.size / 2 - 1] + v.data[v.size / 2]) / 2.0);
        }
    }
    if (invalid > 0) {
        printf("Skipped: %d\n", invalid);
    }
    free(v.data);
    return 0;
}
