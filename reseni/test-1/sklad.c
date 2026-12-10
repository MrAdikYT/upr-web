#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct {
    char *name;
    int count;
    float price;
    int order;     /* poradi na vstupu */
} Item;

/* podle poctu kusu vzestupne, pri shode podle poradi na vstupu */
int compare_count(const void *a, const void *b) {
    const Item *x = *(const Item **) a;
    const Item *y = *(const Item **) b;
    if (x->count != y->count) return x->count - y->count;
    return x->order - y->order;
}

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
        items[i].order = i;
    }

    float total = 0;
    int best = 0;
    for (int i = 0; i < n; i++) {
        total += items[i].count * items[i].price;
        if (items[i].price > items[best].price) best = i;
    }
    printf("Total value: %.2f\n", total);
    printf("Most expensive: %s (%.2f)\n", items[best].name, items[best].price);

    /* polozky k doobjednani seradime pres pole ukazatelu */
    Item **restock = (Item **) malloc(n * sizeof(Item *));
    int k = 0;
    for (int i = 0; i < n; i++) {
        if (items[i].count < minimum) restock[k++] = &items[i];
    }
    qsort(restock, k, sizeof(Item *), compare_count);

    printf("Restock:\n");
    if (k == 0) printf("\tnothing\n");
    for (int i = 0; i < k; i++) {
        printf("\t%s (%d pcs)\n", restock[i]->name, restock[i]->count);
    }
    free(restock);

    for (int i = 0; i < n; i++) free(items[i].name);
    free(items);
    return 0;
}
