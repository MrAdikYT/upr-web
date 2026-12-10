#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct {
    char *name;
    int balance;
} Account;

typedef struct {
    Account *data;
    int size;
    int capacity;
} Bank;

Account *find(Bank *b, const char *name) {
    for (int i = 0; i < b->size; i++) {
        if (strcmp(b->data[i].name, name) == 0) return &b->data[i];
    }
    return NULL;
}

void open_account(Bank *b, const char *name, int amount) {
    if (b->size == b->capacity) {
        b->capacity = b->capacity == 0 ? 4 : b->capacity * 2;
        b->data = (Account *) realloc(b->data, b->capacity * sizeof(Account));
    }
    b->data[b->size].name = (char *) malloc(strlen(name) + 1);
    strcpy(b->data[b->size].name, name);
    b->data[b->size].balance = amount;
    b->size++;
}

int compare(const void *x, const void *y) {
    const Account *a = (const Account *) x;
    const Account *c = (const Account *) y;
    if (a->balance != c->balance) return c->balance - a->balance;
    return strcmp(a->name, c->name);
}

int main(void) {
    Bank bank = {NULL, 0, 0};
    char line[72];

    while (fgets(line, sizeof(line), stdin) != NULL) {
        line[strcspn(line, "\n")] = '\0';
        char *cmd = strtok(line, " ");
        if (cmd == NULL) continue;

        if (strcmp(cmd, "open") == 0) {
            char *name = strtok(NULL, " ");
            int amount = atoi(strtok(NULL, " "));
            if (find(&bank, name) != NULL) {
                printf("Error: account %s exists\n", name);
            } else {
                open_account(&bank, name, amount);
                printf("Opened %s\n", name);
            }
        } else if (strcmp(cmd, "deposit") == 0 || strcmp(cmd, "withdraw") == 0) {
            char *name = strtok(NULL, " ");
            int amount = atoi(strtok(NULL, " "));
            Account *a = find(&bank, name);
            if (a == NULL) {
                printf("Error: unknown account %s\n", name);
            } else if (cmd[0] == 'w' && a->balance < amount) {
                printf("Error: insufficient funds\n");
            } else {
                a->balance += cmd[0] == 'd' ? amount : -amount;
                printf("%s: %d\n", a->name, a->balance);
            }
        } else if (strcmp(cmd, "transfer") == 0) {
            char *from = strtok(NULL, " ");
            char *to = strtok(NULL, " ");
            int amount = atoi(strtok(NULL, " "));
            Account *a = find(&bank, from);
            Account *b = find(&bank, to);
            if (a == NULL) {
                printf("Error: unknown account %s\n", from);
            } else if (b == NULL) {
                printf("Error: unknown account %s\n", to);
            } else if (a->balance < amount) {
                printf("Error: insufficient funds\n");
            } else {
                a->balance -= amount;
                b->balance += amount;
                printf("%s: %d, %s: %d\n", a->name, a->balance, b->name, b->balance);
            }
        } else if (strcmp(cmd, "report") == 0) {
            /* radime kopii, aby se nezmenilo poradi v bance */
            Account *copy = (Account *) malloc((bank.size + 1) * sizeof(Account));
            if (bank.size > 0) memcpy(copy, bank.data, bank.size * sizeof(Account));
            qsort(copy, bank.size, sizeof(Account), compare);
            printf("Report:\n");
            for (int i = 0; i < bank.size; i++) {
                printf("\t%s %d\n", copy[i].name, copy[i].balance);
            }
            free(copy);
        } else {
            printf("Unknown command\n");
        }
    }

    int total = 0;
    for (int i = 0; i < bank.size; i++) total += bank.data[i].balance;
    printf("Total: %d\n", total);

    for (int i = 0; i < bank.size; i++) free(bank.data[i].name);
    free(bank.data);
    return 0;
}
