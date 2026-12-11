#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct {
    int num;   /* citatel */
    int den;   /* jmenovatel, vzdy kladny */
} Fraction;

int gcd(int a, int b)
{
    if (a < 0) a = -a;
    while (b != 0) {
        int t = a % b;
        a = b;
        b = t;
    }
    return a;
}

Fraction reduce(Fraction f)
{
    if (f.den < 0) {
        f.num = -f.num;
        f.den = -f.den;
    }
    int g = gcd(f.num, f.den);
    if (g > 1) {
        f.num /= g;
        f.den /= g;
    }
    return f;
}

/* Precte zlomek "a/b", vrati 1 pri uspechu. */
int parse(const char *s, Fraction *out)
{
    int a, b;
    char rest;
    if (sscanf(s, "%d/%d%c", &a, &b, &rest) != 2 || b == 0) {
        return 0;
    }
    out->num = a;
    out->den = b;
    *out = reduce(*out);
    return 1;
}

void print(Fraction f)
{
    if (f.den == 1) printf("%d\n", f.num);
    else printf("%d/%d\n", f.num, f.den);
}

int main(void)
{
    char line[101];
    while (fgets(line, sizeof(line), stdin) != NULL) {
        char *left = strtok(line, " \n");
        char *op = strtok(NULL, " \n");
        char *right = strtok(NULL, " \n");
        Fraction a, b, r;
        if (left == NULL || op == NULL || right == NULL || strtok(NULL, " \n") != NULL
            || strlen(op) != 1 || !parse(left, &a) || !parse(right, &b)) {
            printf("Invalid input\n");
            continue;
        }
        switch (op[0]) {
        case '+': r.num = a.num * b.den + b.num * a.den; r.den = a.den * b.den; break;
        case '-': r.num = a.num * b.den - b.num * a.den; r.den = a.den * b.den; break;
        case '*': r.num = a.num * b.num; r.den = a.den * b.den; break;
        case '/':
            if (b.num == 0) {
                printf("Division by zero\n");
                continue;
            }
            r.num = a.num * b.den;
            r.den = a.den * b.num;
            break;
        default:
            printf("Invalid input\n");
            continue;
        }
        print(reduce(r));
    }
    return 0;
}
