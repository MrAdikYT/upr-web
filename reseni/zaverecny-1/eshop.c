#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct {
    int id;
    char *name;
    char *category;
    int price;
    int stock;
} Product;

typedef struct {
    Product *data;
    int size;
} Catalog;

/* zkopiruje retezec do nove alokovane pameti presne na delku + 1 */
char *copy_string(const char *s) {
    char *r = (char *) malloc(strlen(s) + 1);
    strcpy(r, s);
    return r;
}

/* vypise cislo s podtrzitky mezi trojicemi cislic, napr. 1_234_567 */
void print_number(long long n) {
    if (n < 0) {
        putchar('-');
        n = -n;
    }
    if (n >= 1000) {
        print_number(n / 1000);
        printf("_%03lld", n % 1000);
    } else {
        printf("%lld", n);
    }
}

/* rozdeli radek podle ';' do pole parts, vrati pocet casti */
int split(char *line, char **parts, int max) {
    int count = 0;
    char *start = line;
    for (char *p = line; ; p++) {
        if (*p == ';' || *p == '\0') {
            int end = *p == '\0';
            *p = '\0';
            if (count < max) parts[count] = start;
            count++;
            if (end) break;
            start = p + 1;
        }
    }
    return count;
}

int load(Catalog *c) {
    char line[102];
    if (fgets(line, sizeof(line), stdin) == NULL) return 0;
    int n = atoi(line);
    c->data = (Product *) malloc((n > 0 ? n : 1) * sizeof(Product));
    c->size = 0;

    for (int i = 1; i <= n; i++) {
        if (fgets(line, sizeof(line), stdin) == NULL) break;
        line[strcspn(line, "\n")] = '\0';
        char *parts[5];
        if (split(line, parts, 5) != 5 || parts[1][0] == '\0' || parts[2][0] == '\0'
            || atoi(parts[3]) < 0 || atoi(parts[4]) < 0) {
            printf("Line %d: invalid record\n", i);
            continue;
        }
        Product *p = &c->data[c->size++];
        p->id = atoi(parts[0]);
        p->name = copy_string(parts[1]);
        p->category = copy_string(parts[2]);
        p->price = atoi(parts[3]);
        p->stock = atoi(parts[4]);
    }
    return 1;
}

long long value(const Product *p) {
    return (long long) p->price * p->stock;
}

void summary(const Catalog *c) {
    long long total = 0;
    for (int i = 0; i < c->size; i++) {
        /* kategorii vypiseme pri jejim prvnim vyskytu */
        int first = 1;
        for (int j = 0; j < i; j++) {
            if (strcmp(c->data[j].category, c->data[i].category) == 0) first = 0;
        }
        if (!first) continue;

        int count = 0, pieces = 0;
        long long sum = 0;
        for (int j = i; j < c->size; j++) {
            if (strcmp(c->data[j].category, c->data[i].category) == 0) {
                count++;
                pieces += c->data[j].stock;
                sum += value(&c->data[j]);
            }
        }
        printf("%s: %d products, %d pcs, value ", c->data[i].category, count, pieces);
        print_number(sum);
        printf("\n");
        total += sum;
    }
    printf("Total value: ");
    print_number(total);
    printf("\n");
}

int compare_name(const void *a, const void *b) {
    const Product *x = *(const Product **) a;
    const Product *y = *(const Product **) b;
    int r = strcmp(x->name, y->name);
    return r != 0 ? r : x->id - y->id;
}

void category(const Catalog *c, const char *name) {
    const Product **list = (const Product **) malloc((c->size + 1) * sizeof(Product *));
    int count = 0;
    for (int i = 0; i < c->size; i++) {
        if (strcmp(c->data[i].category, name) == 0) list[count++] = &c->data[i];
    }
    if (count == 0) {
        printf("No products\n");
    } else {
        qsort(list, count, sizeof(Product *), compare_name);
        for (int i = 0; i < count; i++) {
            printf("%d %s %d", list[i]->id, list[i]->name, list[i]->price);
            if (list[i]->stock == 0) printf(" (sold out)\n");
            else printf(" (%d pcs)\n", list[i]->stock);
        }
    }
    free(list);
}

int compare_value(const void *a, const void *b) {
    const Product *x = *(const Product **) a;
    const Product *y = *(const Product **) b;
    if (value(x) != value(y)) return value(x) > value(y) ? -1 : 1;
    return x->id - y->id;
}

void top(const Catalog *c, int k) {
    const Product **list = (const Product **) malloc((c->size + 1) * sizeof(Product *));
    for (int i = 0; i < c->size; i++) list[i] = &c->data[i];
    qsort(list, c->size, sizeof(Product *), compare_value);
    if (k > c->size) k = c->size;

    printf("<table>\n");
    printf("<tr><th>ID</th><th>Name</th><th>Value</th></tr>\n");
    for (int i = 0; i < k; i++) {
        printf("<tr>\n");
        printf("\t<td>%d</td>\n", list[i]->id);
        printf("\t<td>%s</td>\n", list[i]->name);
        printf("\t<td>");
        print_number(value(list[i]));
        printf("</td>\n");
        printf("</tr>\n");
    }
    printf("</table>\n");
    free(list);
}

int main(int argc, char **argv) {
    int ok = 0, k = 0;
    if (argc == 2 && strcmp(argv[1], "summary") == 0) ok = 1;
    if (argc == 3 && strcmp(argv[1], "category") == 0) ok = 1;
    if (argc == 3 && strcmp(argv[1], "top") == 0) {
        k = atoi(argv[2]);
        ok = k > 0;
    }
    if (!ok) {
        printf("Wrong parameters\n");
        return 1;
    }

    Catalog c = {NULL, 0};
    load(&c);

    if (strcmp(argv[1], "summary") == 0) summary(&c);
    else if (strcmp(argv[1], "category") == 0) category(&c, argv[2]);
    else top(&c, k);

    for (int i = 0; i < c.size; i++) {
        free(c.data[i].name);
        free(c.data[i].category);
    }
    free(c.data);
    return 0;
}
