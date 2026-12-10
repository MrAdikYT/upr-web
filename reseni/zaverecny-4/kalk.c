#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

typedef struct {
    char *name;
    int value;
} Variable;

typedef struct {
    Variable *data;
    int size;
    int capacity;
} Variables;

typedef struct {
    int *data;
    int size;
    int capacity;
} Stack;

void push(Stack *s, int x) {
    if (s->size == s->capacity) {
        s->capacity = s->capacity == 0 ? 8 : s->capacity * 2;
        s->data = (int *) realloc(s->data, s->capacity * sizeof(int));
    }
    s->data[s->size++] = x;
}

int find(const Variables *v, const char *name) {
    for (int i = 0; i < v->size; i++) {
        if (strcmp(v->data[i].name, name) == 0) return i;
    }
    return -1;
}

void set(Variables *v, const char *name, int value) {
    int i = find(v, name);
    if (i >= 0) {
        v->data[i].value = value;
        return;
    }
    if (v->size == v->capacity) {
        v->capacity = v->capacity == 0 ? 4 : v->capacity * 2;
        v->data = (Variable *) realloc(v->data, v->capacity * sizeof(Variable));
    }
    v->data[v->size].name = (char *) malloc(strlen(name) + 1);
    strcpy(v->data[v->size].name, name);
    v->data[v->size].value = value;
    v->size++;
}

void delete(Variables *v, int i) {
    free(v->data[i].name);
    for (int k = i; k < v->size - 1; k++) v->data[k] = v->data[k + 1];
    v->size--;
}

int is_number(const char *s) {
    if (*s == '-') s++;
    if (*s == '\0') return 0;
    for (; *s != '\0'; s++) {
        if (!isdigit((unsigned char) *s)) return 0;
    }
    return 1;
}

int is_name(const char *s) {
    if (*s == '\0') return 0;
    for (; *s != '\0'; s++) {
        if (*s < 'a' || *s > 'z') return 0;
    }
    return 1;
}

/* vyhodnoti vyraz z tokenu ziskanych pres strtok(NULL, " ");
   vrati 1 pri uspechu, jinak vypise chybu a vrati 0 */
int evaluate(const Variables *v, int line, int *result) {
    Stack s = {NULL, 0, 0};
    int ok = 1;
    int any = 0;
    for (char *tok = strtok(NULL, " "); tok != NULL && ok; tok = strtok(NULL, " ")) {
        any = 1;
        if (is_number(tok)) {
            push(&s, atoi(tok));
        } else if (is_name(tok)) {
            int i = find(v, tok);
            if (i < 0) {
                printf("Line %d: unknown variable %s\n", line, tok);
                ok = 0;
            } else {
                push(&s, v->data[i].value);
            }
        } else if (strlen(tok) == 1 && strchr("+-*/%", tok[0]) != NULL) {
            if (s.size < 2) {
                printf("Line %d: invalid expression\n", line);
                ok = 0;
                break;
            }
            int b = s.data[--s.size];
            int a = s.data[--s.size];
            if ((tok[0] == '/' || tok[0] == '%') && b == 0) {
                printf("Line %d: division by zero\n", line);
                ok = 0;
                break;
            }
            switch (tok[0]) {
                case '+': push(&s, a + b); break;
                case '-': push(&s, a - b); break;
                case '*': push(&s, a * b); break;
                case '/': push(&s, a / b); break;
                default:  push(&s, a % b); break;
            }
        } else {
            printf("Line %d: invalid token %s\n", line, tok);
            ok = 0;
        }
    }
    if (ok && (!any || s.size != 1)) {
        printf("Line %d: invalid expression\n", line);
        ok = 0;
    }
    if (ok) *result = s.data[0];
    free(s.data);
    return ok;
}

int compare(const void *a, const void *b) {
    return strcmp(((const Variable *) a)->name, ((const Variable *) b)->name);
}

int main(void) {
    Variables v = {NULL, 0, 0};
    char line[102];
    int number = 0;

    while (fgets(line, sizeof(line), stdin) != NULL) {
        number++;
        line[strcspn(line, "\n")] = '\0';
        char *first = strtok(line, " ");
        if (first == NULL) continue;
        int result;

        if (strcmp(first, "print") == 0) {
            if (evaluate(&v, number, &result)) printf("%d\n", result);
        } else if (strcmp(first, "vars") == 0) {
            if (v.size == 0) {
                printf("No variables\n");
            } else {
                Variable *copy = (Variable *) malloc(v.size * sizeof(Variable));
                memcpy(copy, v.data, v.size * sizeof(Variable));
                qsort(copy, v.size, sizeof(Variable), compare);
                for (int i = 0; i < v.size; i++) printf("%s = %d\n", copy[i].name, copy[i].value);
                free(copy);
            }
        } else if (strcmp(first, "del") == 0) {
            char *name = strtok(NULL, " ");
            int i = name != NULL ? find(&v, name) : -1;
            if (i < 0) printf("Line %d: unknown variable %s\n", number, name != NULL ? name : "");
            else delete(&v, i);
        } else if (is_name(first)) {
            char *eq = strtok(NULL, " ");
            if (eq == NULL || strcmp(eq, "=") != 0) {
                printf("Line %d: invalid command\n", number);
            } else if (evaluate(&v, number, &result)) {
                set(&v, first, result);
            }
        } else {
            printf("Line %d: invalid command\n", number);
        }
    }

    for (int i = 0; i < v.size; i++) free(v.data[i].name);
    free(v.data);
    return 0;
}
