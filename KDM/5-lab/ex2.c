#include <stdio.h>
#include <stdbool.h>

#define N 6

// Перевірка коректності матриці суміжності (тільки 0 та 1)
bool validate_adj_matrix(int M[N][N]) {
    for (int i = 0; i < N; i++) {
        for (int j = 0; j < N; j++) {
            if (M[i][j] != 0 && M[i][j] != 1) {
                printf("Err: element M[%d][%d] = %d, allowed only 0 or 1!\n", i + 1, j + 1, M[i][j]);
                return false;
            }
        }
    }
    return true;
}

// Виведення матриці на екран
void print_matrix(int mat[N][N], const char* title) {
    printf("\n%s:\n", title);
    for (int i = 0; i < N; i++) {
        printf("  ");
        for (int j = 0; j < N; j++) {
            printf("%d ", mat[i][j]);
        }
        printf("\n");
    }
}

// Копіювання матриці
void copy_matrix(int src[N][N], int dst[N][N]) {
    for (int i = 0; i < N; i++) {
        for (int j = 0; j < N; j++) {
            dst[i][j] = src[i][j];
        }
    }
}

// Булеве множення двох квадратних матриць
void bool_mult(int A[N][N], int B[N][N], int C[N][N]) {
    int temp[N][N];
    for (int i = 0; i < N; i++) {
        for (int j = 0; j < N; j++) {
            int val = 0;
            for (int k = 0; k < N; k++) {
                if (A[i][k] && B[k][j]) {
                    val = 1;
                    break;
                }
            }
            temp[i][j] = val;
        }
    }
    copy_matrix(temp, C);
}

// Поелементне логічне АБО (диз'юнкція) двох матриць
void bool_or(int A[N][N], int B[N][N]) {
    for (int i = 0; i < N; i++) {
        for (int j = 0; j < N; j++) {
            A[i][j] = (A[i][j] || B[i][j]) ? 1 : 0;
        }
    }
}

// Спосіб 1: Обчислення через степені матриці суміжності
void reachability_by_powers(int M[N][N], int result[N][N]) {
    int current_power[N][N];
    char title[64];

    copy_matrix(M, result);
    copy_matrix(M, current_power);
    print_matrix(M, "M^1");

    for (int step = 2; step <= N; step++) {
        bool_mult(current_power, M, current_power);
        sprintf(title, "M^%d", step);
        print_matrix(current_power, title);
        bool_or(result, current_power);
    }

    print_matrix(result, "M*");
}

// Спосіб 2: Алгоритм Воршелла
void reachability_by_warshall(int M[N][N], int W[N][N]) {
    char title[64];
    copy_matrix(M, W);

    for (int k = 0; k < N; k++) {
        for (int i = 0; i < N; i++) {
            for (int j = 0; j < N; j++) {
                W[i][j] = (W[i][j] || (W[i][k] && W[k][j])) ? 1 : 0;
            }
        }
        sprintf(title, " W_%d (k = %d)", k + 1, k + 1);
        print_matrix(W, title);
    }

    print_matrix(W, " M* (Worshell)");
}

// Порівняння двох матриць на ідентичність
bool are_equal(int A[N][N], int B[N][N]) {
    for (int i = 0; i < N; i++) {
        for (int j = 0; j < N; j++) {
            if (A[i][j] != B[i][j]) return false;
        }
    }
    return true;
}

int main() {
    // Матриця суміжності для Варіанту 8 (табл. 5.4, ваги не враховуємо)
    int M_var8[N][N] = {
        {0, 1, 0, 1, 0, 0},
        {0, 0, 1, 0, 0, 0},
        {0, 0, 0, 0, 1, 1},
        {0, 1, 0, 0, 1, 0},
        {0, 0, 0, 0, 0, 1},
        {0, 0, 0, 0, 0, 0}
    };

    if (!validate_adj_matrix(M_var8)) {
        return 1;
    }

    int res1[N][N], res2[N][N];

    reachability_by_powers(M_var8, res1);
    printf("\n=============================================\n");
    reachability_by_warshall(M_var8, res2);

    if (are_equal(res1, res2)) {
        printf("\nCorrect!\n");
    } else {
        printf("\nError\n");
    }

    return 0;
}