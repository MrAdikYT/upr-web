#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

typedef struct {
    char *text;
    int count;
} Word;

typedef struct {
    Word *data;
    int size;
    int capacity;
} Dictionary;

int find_word(const Dictionary *d, const char *w) {
    for (int i = 0; i < d->size; i++) {
        if (strcmp(d->data[i].text, w) == 0) return i;
    }
    return -1;
}

void add_word(Dictionary *d, const char *w) {
    int i = find_word(d, w);
    if (i >= 0) {
        d->data[i].count++;
        return;
    }
    if (d->size == d->capacity) {
        d->capacity = d->capacity == 0 ? 8 : d->capacity * 2;
        d->data = (Word *) realloc(d->data, d->capacity * sizeof(Word));
    }
    d->data[d->size].text = (char *) malloc(strlen(w) + 1);
    strcpy(d->data[d->size].text, w);
    d->data[d->size].count = 1;
    d->size++;
}

/* rozdeli radek na slova (useky pismen) a prida je do slovniku */
void process_line(Dictionary *d, const char *line, int *total) {
    char word[71];
    int len = 0;
    for (int i = 0; ; i++) {
        if (isalpha((unsigned char) line[i])) {
            word[len++] = (char) tolower((unsigned char) line[i]);
        } else {
            if (len > 0) {
                word[len] = '\0';
                add_word(d, word);
                (*total)++;
                len = 0;
            }
            if (line[i] == '\0') break;
        }
    }
}

void to_lower(char *s) {
    for (; *s != '\0'; s++) *s = (char) tolower((unsigned char) *s);
}

int main(void) {
    Dictionary d = {NULL, 0, 0};
    int total = 0;
    char line[72];

    /* 1. cast: text az po radek --- */
    while (fgets(line, sizeof(line), stdin) != NULL) {
        line[strcspn(line, "\n")] = '\0';
        if (strcmp(line, "---") == 0) break;
        process_line(&d, line, &total);
    }

    /* 2. cast: dotazy */
    while (fgets(line, sizeof(line), stdin) != NULL) {
        line[strcspn(line, "\n")] = '\0';
        char *cmd = strtok(line, " ");
        char *arg = strtok(NULL, " ");
        char *extra = strtok(NULL, " ");
        if (cmd == NULL) continue;   /* prazdny radek */

        if (extra != NULL) {
            printf("Unknown command\n");
        } else if (strcmp(cmd, "count") == 0 && arg != NULL) {
            to_lower(arg);
            int i = find_word(&d, arg);
            printf("%s: %d\n", arg, i >= 0 ? d.data[i].count : 0);
        } else if (strcmp(cmd, "prefix") == 0 && arg != NULL) {
            to_lower(arg);
            printf("prefix %s:", arg);
            int found = 0;
            for (int i = 0; i < d.size; i++) {
                if (strncmp(d.data[i].text, arg, strlen(arg)) == 0) {
                    printf("%s %s", found ? "," : "", d.data[i].text);
                    found = 1;
                }
            }
            printf("%s\n", found ? "" : " none");
        } else if (strcmp(cmd, "top") == 0 && arg == NULL) {
            int best = -1;
            for (int i = 0; i < d.size; i++) {
                if (best == -1 || d.data[i].count > d.data[best].count) best = i;
            }
            if (best == -1) printf("top: none\n");
            else printf("top: %s (%d)\n", d.data[best].text, d.data[best].count);
        } else {
            printf("Unknown command\n");
        }
    }

    printf("Unique words: %d\n", d.size);
    printf("Total words: %d\n", total);

    for (int i = 0; i < d.size; i++) free(d.data[i].text);
    free(d.data);
    return 0;
}
