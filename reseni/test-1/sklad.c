#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct {
    char *name;
    int count;
    float price;
} Item;

int main(int argc, char **argv) {
    if (argc != 3) {
        printf("Wrong parameters\n");
        return 1;
    }
    int minimum = atoi(argv[1]);
    int n = atoi(argv[2]);
    if (n <= 0) {
        printf("Wrong parameters\n");
        return 1;
    }

    Item *items = (Item *) malloc(n * sizeof(Item));
    if (items == NULL) return 1;

    char line[101];
    for (int i = 0; i < n; i++) {
        if (fgets(line, sizeof(line), stdin) == NULL) {
            n = i;
            break;
        }
        char *name = strtok(line, ",");
        char *count = strtok(NULL, ",");
        char *price = strtok(NULL, ",\n");

        /* nazev ulozit presne na delka + 1 bajtu */
        items[i].name = (char *) malloc(strlen(name) + 1);
        strcpy(items[i].name, name);
        items[i].count = atoi(count);
        items[i].price = (float) atof(price);
    }

    printf("Restock:\n");
    int found = 0;
    for (int i = 0; i < n; i++) {
        if (items[i].count < minimum) {
            printf("\t%s (%d pcs)\n", items[i].name, items[i].count);
            found = 1;
        }
    }
    if (!found) printf("\tnothing\n");

    float total = 0;
    int best = 0;
    for (int i = 0; i < n; i++) {
        total += items[i].count * items[i].price;
        if (items[i].price > items[best].price) best = i;
    }
    printf("Total value: %.2f\n", total);
    printf("Most expensive: %s (%.2f)\n", items[best].name, items[best].price);

    for (int i = 0; i < n; i++) free(items[i].name);
    free(items);
    return 0;
}
