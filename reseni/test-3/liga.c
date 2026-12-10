#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct {
    char *name;
    int points;
    int scored;
    int conceded;
} Team;

typedef struct {
    Team *data;
    int size;
    int capacity;
} Table;

/* vrati index tymu s danym nazvem, pripadne ho prida na konec */
int find_or_add(Table *t, const char *name) {
    for (int i = 0; i < t->size; i++) {
        if (strcmp(t->data[i].name, name) == 0) return i;
    }
    if (t->size == t->capacity) {
        t->capacity = t->capacity == 0 ? 4 : t->capacity * 2;
        t->data = (Team *) realloc(t->data, t->capacity * sizeof(Team));
    }
    Team *team = &t->data[t->size];
    team->name = (char *) malloc(strlen(name) + 1);
    strcpy(team->name, name);
    team->points = 0;
    team->scored = 0;
    team->conceded = 0;
    return t->size++;
}

int compare(const void *a, const void *b) {
    const Team *x = (const Team *) a;
    const Team *y = (const Team *) b;
    if (x->points != y->points) return y->points - x->points;
    int dx = x->scored - x->conceded;
    int dy = y->scored - y->conceded;
    if (dx != dy) return dy - dx;
    if (x->scored != y->scored) return y->scored - x->scored;
    return strcmp(x->name, y->name);
}

int main(void) {
    Table t = {NULL, 0, 0};
    char line[101];

    while (fgets(line, sizeof(line), stdin) != NULL) {
        char *home = strtok(line, ",");
        char *away = strtok(NULL, ",");
        char *score = strtok(NULL, "\n");
        if (home == NULL || away == NULL || score == NULL) continue;

        int g1 = atoi(score);
        int g2 = atoi(strchr(score, ':') + 1);

        int h = find_or_add(&t, home);
        int a = find_or_add(&t, away);
        t.data[h].scored += g1;  t.data[h].conceded += g2;
        t.data[a].scored += g2;  t.data[a].conceded += g1;
        if (g1 > g2) t.data[h].points += 3;
        else if (g1 < g2) t.data[a].points += 3;
        else { t.data[h].points += 1; t.data[a].points += 1; }
    }

    if (t.size == 0) {
        printf("No matches\n");
        return 0;
    }

    qsort(t.data, t.size, sizeof(Team), compare);
    for (int i = 0; i < t.size; i++) {
        Team *x = &t.data[i];
        printf("%d. %s %d (%d:%d)\n", i + 1, x->name, x->points, x->scored, x->conceded);
    }

    for (int i = 0; i < t.size; i++) free(t.data[i].name);
    free(t.data);
    return 0;
}
