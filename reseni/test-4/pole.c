#include <stdio.h>
#include <stdlib.h>
#include <string.h>

/* odstrani opakovane hodnoty (necha prvni vyskyt), vrati novou delku */
int remove_duplicates(int *array, int n) {
    int length = 0;
    for (int i = 0; i < n; i++) {
        int seen = 0;
        for (int j = 0; j < length; j++) {
            if (array[j] == array[i]) {
                seen = 1;
                break;
            }
        }
        if (!seen) array[length++] = array[i];
    }
    return length;
}

/* cyklicky posun o k mist doprava (zaporne k = doleva) */
void rotate(int *array, int n, int k) {
    if (n == 0) return;
    k = ((k % n) + n) % n;
    int *tmp = (int *) malloc(n * sizeof(int));
    for (int i = 0; i < n; i++) tmp[(i + k) % n] = array[i];
    for (int i = 0; i < n; i++) array[i] = tmp[i];
    free(tmp);
}

void print_array(const char *label, const int *array, int n) {
    printf("%s:", label);
    for (int i = 0; i < n; i++) printf(" %d", array[i]);
    printf("\n");
}

int main(int argc, char **argv) {
    if (argc != 2) {
        printf("Wrong parameters\n");
        return 1;
    }
    int k = atoi(argv[1]);

    char line[101];
    fgets(line, sizeof(line), stdin);
    int n = atoi(line);
    if (n <= 0) {
        printf("Invalid input\n");
        return 1;
    }
    int *array = (int *) malloc(n * sizeof(int));

    fgets(line, sizeof(line), stdin);
    char *tok = strtok(line, " \n");
    for (int i = 0; i < n; i++) {
        if (tok == NULL) {
            printf("Invalid input\n");
            free(array);
            return 1;
        }
        array[i] = atoi(tok);
        tok = strtok(NULL, " \n");
    }

    int length = remove_duplicates(array, n);
    print_array("Unique", array, length);
    rotate(array, length, k);
    print_array("Rotated", array, length);
    printf("Removed: %d\n", n - length);

    free(array);
    return 0;
}
