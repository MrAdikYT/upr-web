#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct {
    int rows;
    int cols;
    int **cell;
} Matrix;

Matrix create(int rows, int cols) {
    Matrix m;
    m.rows = rows;
    m.cols = cols;
    m.cell = (int **) malloc(rows * sizeof(int *));
    for (int r = 0; r < rows; r++) m.cell[r] = (int *) malloc(cols * sizeof(int));
    return m;
}

void destroy(Matrix *m) {
    for (int r = 0; r < m->rows; r++) free(m->cell[r]);
    free(m->cell);
}

void print(const Matrix *m) {
    for (int r = 0; r < m->rows; r++) {
        for (int c = 0; c < m->cols; c++) printf("%4d", m->cell[r][c]);
        printf("\n");
    }
}

Matrix transpose(const Matrix *m) {
    Matrix t = create(m->cols, m->rows);
    for (int r = 0; r < m->rows; r++) {
        for (int c = 0; c < m->cols; c++) t.cell[c][r] = m->cell[r][c];
    }
    return t;
}

int main(void) {
    char line[72];
    fgets(line, sizeof(line), stdin);
    int rows = atoi(strtok(line, " "));
    int cols = atoi(strtok(NULL, " "));

    Matrix m = create(rows, cols);
    for (int r = 0; r < rows; r++) {
        fgets(line, sizeof(line), stdin);
        char *tok = strtok(line, " \n");
        for (int c = 0; c < cols; c++) {
            m.cell[r][c] = atoi(tok);
            tok = strtok(NULL, " \n");
        }
    }

    while (fgets(line, sizeof(line), stdin) != NULL) {
        line[strcspn(line, "\n")] = '\0';
        char *cmd = strtok(line, " ");
        if (cmd == NULL) continue;
        char *a = strtok(NULL, " ");
        char *b = strtok(NULL, " ");

        if (strcmp(cmd, "print") == 0) {
            print(&m);
        } else if (strcmp(cmd, "row") == 0 || strcmp(cmd, "col") == 0) {
            int i = atoi(a);
            int is_row = cmd[0] == 'r';
            int limit = is_row ? m.rows : m.cols;
            if (i < 0 || i >= limit) {
                printf("Invalid index\n");
                continue;
            }
            int sum = 0;
            for (int k = 0; k < (is_row ? m.cols : m.rows); k++) {
                sum += is_row ? m.cell[i][k] : m.cell[k][i];
            }
            printf("%s %d sum: %d\n", cmd, i, sum);
        } else if (strcmp(cmd, "max") == 0) {
            int br = 0, bc = 0;
            for (int r = 0; r < m.rows; r++) {
                for (int c = 0; c < m.cols; c++) {
                    if (m.cell[r][c] > m.cell[br][bc]) { br = r; bc = c; }
                }
            }
            printf("max: %d at [%d][%d]\n", m.cell[br][bc], br, bc);
        } else if (strcmp(cmd, "swap") == 0) {
            int i = atoi(a), j = atoi(b);
            if (i < 0 || i >= m.rows || j < 0 || j >= m.rows) {
                printf("Invalid index\n");
                continue;
            }
            int *tmp = m.cell[i];
            m.cell[i] = m.cell[j];
            m.cell[j] = tmp;
        } else if (strcmp(cmd, "transpose") == 0) {
            Matrix t = transpose(&m);
            destroy(&m);
            m = t;
        } else {
            printf("Unknown command\n");
        }
    }

    destroy(&m);
    return 0;
}
