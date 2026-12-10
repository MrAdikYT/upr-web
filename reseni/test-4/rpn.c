#include <stdio.h>
#include <stdlib.h>
#include <string.h>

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

int pop(Stack *s) {
    return s->data[--s->size];
}

int is_number(const char *s) {
    if (*s == '-') s++;
    if (*s == '\0') return 0;
    for (; *s != '\0'; s++) {
        if (*s < '0' || *s > '9') return 0;
    }
    return 1;
}

/* vyhodnoti radek; vrati NULL pri uspechu, jinak text chyby */
const char *evaluate(char *line, int *result) {
    Stack s = {NULL, 0, 0};
    const char *error = NULL;

    for (char *tok = strtok(line, " "); tok != NULL; tok = strtok(NULL, " ")) {
        if (is_number(tok)) {
            push(&s, atoi(tok));
        } else if (strlen(tok) == 1 && strchr("+-*/", tok[0]) != NULL) {
            if (s.size < 2) { error = "not enough operands"; break; }
            int b = pop(&s);
            int a = pop(&s);
            if (tok[0] == '+') push(&s, a + b);
            else if (tok[0] == '-') push(&s, a - b);
            else if (tok[0] == '*') push(&s, a * b);
            else {
                if (b == 0) { error = "division by zero"; break; }
                push(&s, a / b);
            }
        } else {
            error = "invalid token";
            break;
        }
    }

    if (error == NULL && s.size != 1) error = "too many operands";
    if (error == NULL) *result = s.data[0];
    free(s.data);
    return error;
}

int main(void) {
    char line[101];
    while (fgets(line, sizeof(line), stdin) != NULL) {
        line[strcspn(line, "\n")] = '\0';
        if (strspn(line, " ") == strlen(line)) continue;   /* prazdny radek */

        int result;
        const char *error = evaluate(line, &result);
        if (error != NULL) printf("Error: %s\n", error);
        else printf("%d\n", result);
    }
    return 0;
}
