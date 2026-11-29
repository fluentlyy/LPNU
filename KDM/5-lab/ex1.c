#include <stdio.h>
#include <stdbool.h>
#include <limits.h>

#define N 8

// Функція перевірки коректності вагової матриці
bool validate_matrix(int W[N][N]) {
    for (int i = 0; i < N; i++) {
        if (W[i][i] != 0) {
            printf("Error\n");
            return false;
        }
        for (int j = 0; j < N; j++) {
            if (W[i][j] < 0) {
                printf("Error\n");
                return false;
            }
            if (W[i][j] != W[j][i]) {
               printf("Error\n");
                return false;
            }
        }
    }
    return true;
}

// Алгоритм найближчого сусіда для пошуку гамільтонового циклу
void nearest_neighbor_tsp(int W[N][N], int start_vertex) {
    if (start_vertex < 1 || start_vertex > N) {
        printf("Error\n");
        return;
    }

    int start_idx = start_vertex - 1;
    bool visited[N] = { false };
    int route[N + 1];
    int total_weight = 0;

    visited[start_idx] = true;
    int current = start_idx;
    route[0] = start_vertex;

    // Проходимо решту N - 1 вершин
    for (int step = 1; step < N; step++) {
        int nearest = -1;
        int min_dist = INT_MAX;

        for (int next_v = 0; next_v < N; next_v++) {
            if (!visited[next_v] && W[current][next_v] < min_dist) {
                min_dist = W[current][next_v];
                nearest = next_v;
            }
        }

        visited[nearest] = true;
        route[step] = nearest + 1;
        total_weight += min_dist;
        current = nearest;
    }

    // Останній прохід: повернення у початкову вершину
    total_weight += W[current][start_idx];
    route[N] = start_vertex;

    // Виведення результату
    printf("Gamilton loop: ");
    for (int i = 0; i <= N; i++) {
        printf("%d", route[i]);
        if (i < N) {
            printf(" - ");
        }
    }
    printf("\n Loop weight: %d\n", total_weight);
}

int main() {
    // Вагова матриця для Варіанту 8 (табл. 5.2)
    int W_var8[N][N] = {
        {0, 7, 3, 5, 4, 6, 2, 3},
        {7, 0, 6, 1, 5, 1, 1, 2},
        {3, 6, 0, 5, 1, 7, 5, 5},
        {5, 1, 5, 0, 3, 3, 2, 3},
        {4, 5, 1, 3, 0, 2, 2, 3},
        {6, 1, 7, 3, 2, 0, 5, 7},
        {2, 1, 5, 2, 2, 5, 0, 5},
        {3, 2, 5, 3, 3, 7, 5, 0}
    };

    if (validate_matrix(W_var8)) {
        nearest_neighbor_tsp(W_var8, 1);
    }

    return 0;
}