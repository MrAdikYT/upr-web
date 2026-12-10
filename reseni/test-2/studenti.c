#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct {
    char *name;
    int points[3];
    float average;
} Student;

int compare(const void *a, const void *b) {
    const Student *s1 = (const Student *) a;
    const Student *s2 = (const Student *) b;
    if (s1->average > s2->average) return -1;
    if (s1->average < s2->average) return 1;
    return strcmp(s1->name, s2->name);
}

int main(int argc, char **argv) {
    if (argc != 2) {
        printf("Wrong parameters\n");
        return 1;
    }
    int limit = atoi(argv[1]);

    char line[101];
    if (fgets(line, sizeof(line), stdin) == NULL) return 1;
    int n = atoi(line);

    Student *students = (Student *) malloc(n * sizeof(Student));
    if (students == NULL) return 1;

    for (int i = 0; i < n; i++) {
        fgets(line, sizeof(line), stdin);
        char *name = strtok(line, ";");
        students[i].name = (char *) malloc(strlen(name) + 1);
        strcpy(students[i].name, name);
        int sum = 0;
        for (int j = 0; j < 3; j++) {
            students[i].points[j] = atoi(strtok(NULL, ";\n"));
            sum += students[i].points[j];
        }
        students[i].average = sum / 3.0f;
    }

    qsort(students, n, sizeof(Student), compare);

    int failed = 0;
    for (int i = 0; i < n; i++) {
        printf("%2d. %-12s%6.2f", i + 1, students[i].name, students[i].average);
        if (students[i].average < limit) {
            printf(" FAIL");
            failed++;
        }
        printf("\n");
    }
    printf("Failed: %d/%d\n", failed, n);

    for (int i = 0; i < n; i++) free(students[i].name);
    free(students);
    return 0;
}
