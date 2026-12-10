#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct {
    char *name;
    int *points;   /* dynamicke pole bodu */
    int count;
    float average;
} Student;

int compare_points(const void *a, const void *b) {
    return *(const int *) b - *(const int *) a;   /* sestupne */
}

int compare(const void *a, const void *b) {
    const Student *s1 = (const Student *) a;
    const Student *s2 = (const Student *) b;
    if (s1->average > s2->average) return -1;
    if (s1->average < s2->average) return 1;
    return strcmp(s1->name, s2->name);
}

/* nacte studenta z radku "jmeno;b1;b2;..." */
void parse_student(Student *s, char *line) {
    char *name = strtok(line, ";\n");
    s->name = (char *) malloc(strlen(name) + 1);
    strcpy(s->name, name);

    s->points = NULL;
    s->count = 0;
    int capacity = 0;
    int sum = 0;
    for (char *tok = strtok(NULL, ";\n"); tok != NULL; tok = strtok(NULL, ";\n")) {
        if (s->count == capacity) {
            capacity = capacity == 0 ? 4 : capacity * 2;
            s->points = (int *) realloc(s->points, capacity * sizeof(int));
        }
        s->points[s->count++] = atoi(tok);
        sum += atoi(tok);
    }
    s->average = (float) sum / s->count;
    qsort(s->points, s->count, sizeof(int), compare_points);
}

int main(int argc, char **argv) {
    if (argc != 2) {
        printf("Wrong parameters\n");
        return 1;
    }
    int limit = atoi(argv[1]);

    char line[101];
    fgets(line, sizeof(line), stdin);
    int n = atoi(line);

    Student *students = (Student *) malloc(n * sizeof(Student));
    for (int i = 0; i < n; i++) {
        fgets(line, sizeof(line), stdin);
        parse_student(&students[i], line);
    }

    qsort(students, n, sizeof(Student), compare);

    int failed = 0;
    for (int i = 0; i < n; i++) {
        Student *s = &students[i];
        printf("%2d. %-12s%6.2f [", i + 1, s->name, s->average);
        for (int j = 0; j < s->count; j++) printf(j == 0 ? "%d" : " %d", s->points[j]);
        printf("]");
        if (s->average < limit) {
            printf(" FAIL");
            failed++;
        }
        printf("\n");
    }
    printf("Failed: %d/%d\n", failed, n);

    for (int i = 0; i < n; i++) {
        free(students[i].name);
        free(students[i].points);
    }
    free(students);
    return 0;
}
