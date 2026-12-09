#include <stdio.h>

#define MAX_V 50
#define MAX_E (MAX_V * (MAX_V - 1) / 2)

typedef struct {
    int u;      // перша вершина (0..n-1)
    int v;      // друга вершина (0..n-1)
    int weight; // вага ребра
} Edge;

// Виведення поточного розбиття вершин на підмножини
void print_sets(int comp[], int n) {
    int printed[MAX_V] = {0};
    printf("   Sets: ");
    for (int i = 0; i < n; i++) {
        if (!printed[i]) {
            printf("{");
            int first = 1;
            for (int j = i; j < n; j++) {
                if (comp[j] == comp[i]) {
                    if (!first) printf(", ");
                    printf("%d", j + 1);
                    printed[j] = 1;
                    first = 0;
                }
            }
            printf("} ");
        }
    }
    printf("\n");
}

int main(void) {
    int n;
    int matrix[MAX_V][MAX_V];
    Edge edges[MAX_E];
    Edge mst[MAX_V];
    int comp[MAX_V];
    int edge_count = 0;

    printf("Enter number of vertices (2 to %d): ", MAX_V);
    if (scanf("%d", &n) != 1 || n < 2 || n > MAX_V) {
        printf("Error: invalid number of vertices.\n");
        return 1;
    }

    printf("Enter %dx%d weight matrix\n", n, n);
    printf("(0 on main diagonal, -1 if no edge / infinity):\n");
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < n; j++) {
            if (scanf("%d", &matrix[i][j]) != 1) {
                printf("Error: non-integer input.\n");
                return 1;
            }
            if (i == j && matrix[i][j] != 0) {
                printf("Error: main diagonal elements must be 0.\n");
                return 1;
            }
            if (i != j && (matrix[i][j] < -1 || matrix[i][j] == 0)) {
                printf("Error: edge weight must be > 0 (or -1 if no edge).\n");
                return 1;
            }
        }
    }

    // Перевірка симетричності матриці (неорієнтований граф)
    for (int i = 0; i < n; i++) {
        for (int j = i + 1; j < n; j++) {
            if (matrix[i][j] != matrix[j][i]) {
                printf("Error: matrix is not symmetric at [%d][%d] and [%d][%d].\n",
                       i + 1, j + 1, j + 1, i + 1);
                return 1;
            }
            if (matrix[i][j] > 0) {
                edges[edge_count].u = i;
                edges[edge_count].v = j;
                edges[edge_count].weight = matrix[i][j];
                edge_count++;
            }
        }
    }

    // Крок 1. Сортування ребер за зростанням ваги
    for (int i = 0; i < edge_count - 1; i++) {
        for (int j = 0; j < edge_count - 1 - i; j++) {
            if (edges[j].weight > edges[j + 1].weight) {
                Edge temp = edges[j];
                edges[j] = edges[j + 1];
                edges[j + 1] = temp;
            }
        }
    }

    printf("\nStep 1. Sorted edges:\n");
    for (int i = 0; i < edge_count; i++) {
        printf("(%d, %d) = %d; ", edges[i].u + 1, edges[i].v + 1, edges[i].weight);
    }
    printf("\n");

    // Крок 2. Розбиття вершин на одноелементні підмножини
    for (int i = 0; i < n; i++) {
        comp[i] = i;
    }
    printf("\nStep 2. Initial partition:\n");
    print_sets(comp, n);

    // Кроки 3-4. Основний цикл алгоритму Краскала
    printf("\nSteps 3-4. Building MST:\n");
    int mst_count = 0;
    int total_weight = 0;

    for (int i = 0; i < edge_count && mst_count < n - 1; i++) {
        int u = edges[i].u;
        int v = edges[i].v;
        int w = edges[i].weight;

        printf("Checking edge (%d, %d) with weight %d -> ", u + 1, v + 1, w);

        if (comp[u] != comp[v]) {
            mst[mst_count++] = edges[i];
            total_weight += w;

            int old_comp = comp[v];
            int new_comp = comp[u];
            for (int k = 0; k < n; k++) {
                if (comp[k] == old_comp) {
                    comp[k] = new_comp;
                }
            }
            printf("ADDED to MST (%d/%d)\n", mst_count, n - 1);
            print_sets(comp, n);
        } else {
            printf("SKIPPED (creates a cycle)\n");
        }
    }

    if (mst_count < n - 1) {
        printf("\nError: graph is disconnected, MST does not exist.\n");
        return 1;
    }

    printf("\n=== RESULT (MST) ===\n");
    printf("Vertices V = {");
    for (int i = 0; i < n; i++) {
        printf("%d%s", i + 1, (i < n - 1) ? ", " : "");
    }
    printf("}\n");

    printf("Edges T = {");
    for (int i = 0; i < mst_count; i++) {
        printf("(%d, %d)%s", mst[i].u + 1, mst[i].v + 1, (i < mst_count - 1) ? ", " : "");
    }
    printf("}\n");

    printf("Total MST weight = %d\n", total_weight);

    return 0;
}