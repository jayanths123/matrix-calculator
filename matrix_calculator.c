#include <stdio.h>
#include <stdlib.h>

int **create_matrix(int rows, int cols) {
    int **mat = (int **)malloc((size_t)rows * sizeof(int *));
    if (!mat) return NULL;
    for (int i = 0; i < rows; i++) {
        mat[i] = (int *)malloc((size_t)cols * sizeof(int));
        if (!mat[i]) {
            for (int k = 0; k < i; k++) free(mat[k]);
            free(mat);
            return NULL;
        }
    }
    return mat;
}

void free_matrix(int **mat, int rows) {
    if (!mat) return;
    for (int i = 0; i < rows; i++) {
        free(mat[i]);
    }
    free(mat);
}

void read_matrix(int **mat, int rows, int cols, const char *label) {
    printf("Enter elements for %s (%dx%d):\n", label, rows, cols);
    for (int i = 0; i < rows; i++) {
        for (int j = 0; j < cols; j++) {
            scanf("%d", &mat[i][j]);
        }
    }
}

void print_matrix(int **mat, int rows, int cols) {
    for (int i = 0; i < rows; i++) {
        for (int j = 0; j < cols; j++) {
            printf("%6d ", mat[i][j]);
        }
        printf("\n");
    }
}

int main(void) {
    int choice;
    printf("1. Matrix Addition\n2. Matrix Multiplication\nChoose operation: ");
    if (scanf("%d", &choice) != 1) return 1;

    if (choice == 1) {
        int r, c;
        printf("Enter rows and columns: ");
        scanf("%d %d", &r, &c);
        if (r <= 0 || c <= 0) return 1;

        int **a = create_matrix(r, c);
        int **b = create_matrix(r, c);
        int **sum = create_matrix(r, c);

        read_matrix(a, r, c, "Matrix A");
        read_matrix(b, r, c, "Matrix B");

        for (int i = 0; i < r; i++) {
            for (int j = 0; j < c; j++) {
                sum[i][j] = a[i][j] + b[i][j];
            }
        }

        printf("\nResult (A + B):\n");
        print_matrix(sum, r, c);

        free_matrix(a, r);
        free_matrix(b, r);
        free_matrix(sum, r);
    } else if (choice == 2) {
        int r1, c1, r2, c2;
        printf("Enter rows and columns of Matrix A: ");
        scanf("%d %d", &r1, &c1);
        printf("Enter rows and columns of Matrix B: ");
        scanf("%d %d", &r2, &c2);

        if (r1 <= 0 || c1 <= 0 || r2 <= 0 || c2 <= 0 || c1 != r2) {
            printf("Invalid dimensions for multiplication (cols of A must equal rows of B).\n");
            return 1;
        }

        int **a = create_matrix(r1, c1);
        int **b = create_matrix(r2, c2);
        int **prod = create_matrix(r1, c2);

        read_matrix(a, r1, c1, "Matrix A");
        read_matrix(b, r2, c2, "Matrix B");

        for (int i = 0; i < r1; i++) {
            for (int j = 0; j < c2; j++) {
                prod[i][j] = 0;
                for (int k = 0; k < c1; k++) {
                    prod[i][j] += a[i][k] * b[k][j];
                }
            }
        }

        printf("\nResult (A x B):\n");
        print_matrix(prod, r1, c2);

        free_matrix(a, r1);
        free_matrix(b, r2);
        free_matrix(prod, r1);
    } else {
        printf("Invalid choice.\n");
    }

    return 0;
}
