#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

typedef struct {
    char *name;
    int played, wins, draws, losses;
    int scored, conceded;
} Team;

typedef struct {
    int home, away;    /* indexy tymu */
    int g1, g2;
} Match;

typedef struct {
    Team *teams;
    int team_count, team_cap;
    Match *matches;
    int match_count, match_cap;
} League;

int find_team(const League *l, const char *name) {
    for (int i = 0; i < l->team_count; i++) {
        if (strcmp(l->teams[i].name, name) == 0) return i;
    }
    return -1;
}

int add_team(League *l, const char *name) {
    int i = find_team(l, name);
    if (i >= 0) return i;
    if (l->team_count == l->team_cap) {
        l->team_cap = l->team_cap == 0 ? 4 : l->team_cap * 2;
        l->teams = (Team *) realloc(l->teams, l->team_cap * sizeof(Team));
    }
    Team *t = &l->teams[l->team_count];
    memset(t, 0, sizeof(Team));
    t->name = (char *) malloc(strlen(name) + 1);
    strcpy(t->name, name);
    return l->team_count++;
}

void update(Team *t, int scored, int conceded) {
    t->played++;
    t->scored += scored;
    t->conceded += conceded;
    if (scored > conceded) t->wins++;
    else if (scored == conceded) t->draws++;
    else t->losses++;
}

int is_digits(const char *s) {
    if (*s == '\0') return 0;
    for (; *s != '\0'; s++) {
        if (!isdigit((unsigned char) *s)) return 0;
    }
    return 1;
}

/* zpracuje radek "domaci,hoste,g1:g2"; vrati 0, pokud je neplatny */
int add_match(League *l, char *line) {
    char *home = strtok(line, ",");
    char *away = strtok(NULL, ",");
    char *score = strtok(NULL, ",");
    if (home == NULL || away == NULL || score == NULL || strtok(NULL, ",") != NULL) return 0;
    if (strcmp(home, away) == 0) return 0;
    char *colon = strchr(score, ':');
    if (colon == NULL) return 0;
    *colon = '\0';
    if (!is_digits(score) || !is_digits(colon + 1)) return 0;

    int g1 = atoi(score), g2 = atoi(colon + 1);
    int h = add_team(l, home);
    int a = add_team(l, away);
    update(&l->teams[h], g1, g2);
    update(&l->teams[a], g2, g1);

    if (l->match_count == l->match_cap) {
        l->match_cap = l->match_cap == 0 ? 4 : l->match_cap * 2;
        l->matches = (Match *) realloc(l->matches, l->match_cap * sizeof(Match));
    }
    Match m = {h, a, g1, g2};
    l->matches[l->match_count++] = m;
    return 1;
}

int points(const Team *t) {
    return 3 * t->wins + t->draws;
}

int compare(const void *a, const void *b) {
    const Team *x = *(const Team **) a;
    const Team *y = *(const Team **) b;
    if (points(x) != points(y)) return points(y) - points(x);
    int dx = x->scored - x->conceded, dy = y->scored - y->conceded;
    if (dx != dy) return dy - dx;
    if (x->scored != y->scored) return y->scored - x->scored;
    return strcmp(x->name, y->name);
}

void print_table(const League *l) {
    const Team **order = (const Team **) malloc((l->team_count + 1) * sizeof(Team *));
    for (int i = 0; i < l->team_count; i++) order[i] = &l->teams[i];
    qsort(order, l->team_count, sizeof(Team *), compare);
    for (int i = 0; i < l->team_count; i++) {
        const Team *t = order[i];
        printf("%2d. %-12s %2d %2d %2d %2d %3d:%-3d %3d\n", i + 1, t->name, t->played,
               t->wins, t->draws, t->losses, t->scored, t->conceded, points(t));
    }
    free(order);
}

void print_team(const League *l, const char *name) {
    int idx = find_team(l, name);
    if (idx < 0) {
        printf("Unknown team %s\n", name);
        return;
    }
    for (int i = 0; i < l->match_count; i++) {
        const Match *m = &l->matches[i];
        if (m->home == idx || m->away == idx) {
            printf("%s %d:%d %s\n", l->teams[m->home].name, m->g1, m->g2, l->teams[m->away].name);
        }
    }
    const Team *t = &l->teams[idx];
    printf("%s: %d-%d-%d, %d points\n", t->name, t->wins, t->draws, t->losses, points(t));
}

void print_h2h(const League *l, const char *a, const char *b) {
    int x = find_team(l, a), y = find_team(l, b);
    if (x < 0 || y < 0) {
        printf("Unknown team %s\n", x < 0 ? a : b);
        return;
    }
    int wa = 0, wb = 0, d = 0;
    for (int i = 0; i < l->match_count; i++) {
        const Match *m = &l->matches[i];
        int ga, gb;
        if (m->home == x && m->away == y) { ga = m->g1; gb = m->g2; }
        else if (m->home == y && m->away == x) { ga = m->g2; gb = m->g1; }
        else continue;
        if (ga > gb) wa++;
        else if (ga < gb) wb++;
        else d++;
    }
    printf("%s %d, %s %d, draws %d\n", a, wa, b, wb, d);
}

int main(void) {
    League l = {NULL, 0, 0, NULL, 0, 0};
    char line[102];
    int number = 0;

    while (fgets(line, sizeof(line), stdin) != NULL) {
        number++;
        line[strcspn(line, "\n")] = '\0';
        if (strcmp(line, "---") == 0) break;
        if (line[0] == '\0') continue;
        if (!add_match(&l, line)) printf("Line %d: invalid match\n", number);
    }

    while (fgets(line, sizeof(line), stdin) != NULL) {
        line[strcspn(line, "\n")] = '\0';
        char *cmd = strtok(line, " ");
        if (cmd == NULL) continue;
        char *a = strtok(NULL, " ");
        char *b = strtok(NULL, " ");
        if (strcmp(cmd, "table") == 0 && a == NULL) print_table(&l);
        else if (strcmp(cmd, "team") == 0 && a != NULL && b == NULL) print_team(&l, a);
        else if (strcmp(cmd, "h2h") == 0 && b != NULL && strtok(NULL, " ") == NULL) print_h2h(&l, a, b);
        else printf("Unknown command\n");
    }

    for (int i = 0; i < l.team_count; i++) free(l.teams[i].name);
    free(l.teams);
    free(l.matches);
    return 0;
}
