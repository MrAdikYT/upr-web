#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>

#define MAX_POINTS 100

typedef struct {
    char name[21];
    int x;
    int y;
} Point;

double distance(Point p)
{
    return sqrt((double) p.x * p.x + (double) p.y * p.y);
}

int compare(const void *a, const void *b)
{
    const Point *p = a;
    const Point *q = b;
    double dp = distance(*p), dq = distance(*q);
    if (dp < dq) return -1;
    if (dp > dq) return 1;
    return strcmp(p->name, q->name);
}

int main(void)
{
    Point points[MAX_POINTS];
    int count = 0;
    char line[101];

    while (fgets(line, sizeof(line), stdin) != NULL && count < MAX_POINTS) {
        char *name = strtok(line, " \n");
        char *xs = strtok(NULL, " \n");
        char *ys = strtok(NULL, " \n");
        if (name == NULL || xs == NULL || ys == NULL || strtok(NULL, " \n") != NULL
            || strlen(name) > 20) {
            printf("Invalid line\n");
            continue;
        }
        Point p;
        strcpy(p.name, name);
        p.x = atoi(xs);
        p.y = atoi(ys);
        points[count++] = p;
    }

    if (count == 0) {
        printf("No points\n");
        return 0;
    }

    qsort(points, count, sizeof(Point), compare);
    printf("Nearest: %s (%d, %d)\n", points[0].name, points[0].x, points[0].y);
    for (int i = 0; i < count; i++) {
        printf("%-10s%8.2f\n", points[i].name, distance(points[i]));
    }

    Point far = points[count - 1];
    printf("Farthest: %s (%d, %d)\n", far.name, far.x, far.y);
    return 0;
}
