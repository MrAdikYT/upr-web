#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

typedef struct {
    int normalize;
    int cipher;
    int shift;
    int words;
} Options;

typedef struct {
    char *text;
    int count;
} Word;

typedef struct {
    Word *data;
    int size;
    int capacity;
} Dictionary;

int is_number(const char *s) {
    if (*s == '-') s++;
    if (*s == '\0') return 0;
    for (; *s != '\0'; s++) {
        if (!isdigit((unsigned char) *s)) return 0;
    }
    return 1;
}

/* vrati 1 pri spravnych parametrech */
int parse_args(int argc, char **argv, Options *o) {
    o->normalize = o->cipher = o->shift = o->words = 0;
    for (int i = 1; i < argc; i++) {
        if (strcmp(argv[i], "-n") == 0) {
            if (o->normalize) return 0;
            o->normalize = 1;
        } else if (strcmp(argv[i], "-w") == 0) {
            if (o->words) return 0;
            o->words = 1;
        } else if (strcmp(argv[i], "-c") == 0) {
            if (o->cipher || i + 1 >= argc || !is_number(argv[i + 1])) return 0;
            o->cipher = 1;
            o->shift = atoi(argv[++i]);
        } else {
            return 0;
        }
    }
    return 1;
}

/* orizne mezery na zacatku a konci a slouci vice mezer do jedne (na miste) */
void normalize(char *s) {
    int w = 0;
    for (int r = 0; s[r] != '\0'; r++) {
        if (s[r] == ' ' && (w == 0 || s[w - 1] == ' ')) continue;
        s[w++] = s[r];
    }
    if (w > 0 && s[w - 1] == ' ') w--;
    s[w] = '\0';
}

void caesar(char *s, int shift) {
    shift = ((shift % 26) + 26) % 26;
    for (; *s != '\0'; s++) {
        if (*s >= 'a' && *s <= 'z') *s = (char) ('a' + (*s - 'a' + shift) % 26);
        else if (*s >= 'A' && *s <= 'Z') *s = (char) ('A' + (*s - 'A' + shift) % 26);
    }
}

void add_word(Dictionary *d, const char *w) {
    for (int i = 0; i < d->size; i++) {
        if (strcmp(d->data[i].text, w) == 0) {
            d->data[i].count++;
            return;
        }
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

/* prida slova z radku do slovniku, vrati jejich pocet */
int count_words(Dictionary *d, const char *line) {
    char word[101];
    int len = 0, total = 0;
    for (int i = 0; ; i++) {
        if (isalpha((unsigned char) line[i])) {
            word[len++] = (char) tolower((unsigned char) line[i]);
        } else {
            if (len > 0) {
                word[len] = '\0';
                add_word(d, word);
                total++;
                len = 0;
            }
            if (line[i] == '\0') break;
        }
    }
    return total;
}

int compare(const void *a, const void *b) {
    const Word *x = (const Word *) a;
    const Word *y = (const Word *) b;
    if (x->count != y->count) return y->count - x->count;
    return strcmp(x->text, y->text);
}

int main(int argc, char **argv) {
    Options o;
    if (!parse_args(argc, argv, &o)) {
        printf("Wrong parameters\n");
        return 1;
    }

    Dictionary d = {NULL, 0, 0};
    int lines = 0, total = 0;
    char line[102];

    while (fgets(line, sizeof(line), stdin) != NULL) {
        line[strcspn(line, "\n")] = '\0';
        if (o.normalize) normalize(line);
        if (o.cipher) caesar(line, o.shift);
        printf("%s\n", line);
        lines++;
        if (o.words) total += count_words(&d, line);
    }

    if (o.words) {
        printf("---\n");
        printf("Lines: %d\n", lines);
        printf("Words: %d\n", total);
        printf("Unique: %d\n", d.size);
        if (d.size > 0) qsort(d.data, d.size, sizeof(Word), compare);
        for (int i = 0; i < d.size && i < 5; i++) {
            printf("%d. %s (%d)\n", i + 1, d.data[i].text, d.data[i].count);
        }
    }

    for (int i = 0; i < d.size; i++) free(d.data[i].text);
    free(d.data);
    return 0;
}
