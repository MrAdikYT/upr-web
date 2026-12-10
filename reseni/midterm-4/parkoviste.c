#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct {
    char *plate;
    int arrival;   /* minuty od pulnoci */
} Car;

typedef struct {
    Car *data;
    int size;
    int capacity;
} Parking;

int find(const Parking *p, const char *plate) {
    for (int i = 0; i < p->size; i++) {
        if (strcmp(p->data[i].plate, plate) == 0) return i;
    }
    return -1;
}

void add(Parking *p, const char *plate, int time) {
    if (p->size == p->capacity) {
        p->capacity = p->capacity == 0 ? 4 : p->capacity * 2;
        p->data = (Car *) realloc(p->data, p->capacity * sizeof(Car));
    }
    p->data[p->size].plate = (char *) malloc(strlen(plate) + 1);
    strcpy(p->data[p->size].plate, plate);
    p->data[p->size].arrival = time;
    p->size++;
}

/* odstrani auto na indexu i, zbytek posune doleva (zachova poradi) */
void remove_at(Parking *p, int i) {
    free(p->data[i].plate);
    for (int k = i; k < p->size - 1; k++) p->data[k] = p->data[k + 1];
    p->size--;
}

int parse_time(const char *s) {
    return atoi(s) * 60 + atoi(s + 3);   /* "HH:MM" */
}

int main(int argc, char **argv) {
    if (argc != 2) {
        printf("Wrong parameters\n");
        return 1;
    }
    int rate = atoi(argv[1]);

    Parking p = {NULL, 0, 0};
    int revenue = 0;
    char line[72];

    while (fgets(line, sizeof(line), stdin) != NULL) {
        line[strcspn(line, "\n")] = '\0';
        char *time = strtok(line, " ");
        char *action = strtok(NULL, " ");
        char *plate = strtok(NULL, " ");
        if (time == NULL || action == NULL || plate == NULL) continue;
        int t = parse_time(time);
        int i = find(&p, plate);

        if (strcmp(action, "in") == 0) {
            if (i >= 0) {
                printf("Error: %s already parked\n", plate);
            } else {
                add(&p, plate, t);
                printf("%s parked\n", plate);
            }
        } else if (strcmp(action, "out") == 0) {
            if (i < 0) {
                printf("Error: %s not found\n", plate);
            } else {
                int minutes = t - p.data[i].arrival;
                int hours = (minutes + 59) / 60;
                if (hours < 1) hours = 1;
                int fee = hours * rate;
                revenue += fee;
                printf("%s left after %dh %02dm, fee %d\n", plate, minutes / 60, minutes % 60, fee);
                remove_at(&p, i);
            }
        }
    }

    printf("Still parked: %d\n", p.size);
    for (int i = 0; i < p.size; i++) printf("\t%s\n", p.data[i].plate);
    printf("Revenue: %d\n", revenue);

    for (int i = 0; i < p.size; i++) free(p.data[i].plate);
    free(p.data);
    return 0;
}
