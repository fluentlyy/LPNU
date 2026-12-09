#include <stdio.h>

#define MAX_LEN 100
#define MAX_V (MAX_LEN + 2)

// Перевірка, чи є вершина k у залишку коду code[start .. len-1]
int is_in_code(int code[], int start, int len, int k) {
    for (int j = start; j < len; j++) {
        if (code[j] == k) {
            return 1;
        }
    }
    return 0;
}

// Виведення поточного стану коду та множини невикористаних вершин X
void print_state(int code[], int start, int len, int used[], int n) {
    printf("   Code: [");
    for (int j = start; j < len; j++) {
        printf("%d%s", code[j], (j < len - 1) ? ", " : "");
    }
    printf("] | X: {");
    int first = 1;
    for (int k = 1; k <= n; k++) {
        if (!used[k]) {
            if (!first) printf(", ");
            printf("%d", k);
            first = 0;
        }
    }
    printf("}\n");
}

int main(void) {
    int len;
    int code[MAX_LEN];
    int used[MAX_V + 1] = {0};
    int edge_u[MAX_V], edge_v[MAX_V];
    int edge_count = 0;

    printf("Enter Prufer code length (1 to %d): ", MAX_LEN);
    if (scanf("%d", &len) != 1 || len < 1 || len > MAX_LEN) {
        printf("Error: invalid code length.\n");
        return 1;
    }

    int n = len + 2;
    printf("Number of tree vertices n = %d (vertices 1 to %d).\n", n, n);
    printf("Enter %d integers of the Prufer code separated by spaces:\n", len);

    for (int i = 0; i < len; i++) {
        if (scanf("%d", &code[i]) != 1) {
            printf("Error: non-integer input.\n");
            return 1;
        }
        if (code[i] < 1 || code[i] > n) {
            printf("Error: element %d is out of range [1, %d].\n", code[i], n);
            return 1;
        }
    }

    printf("\n=== PRUFER CODE DECODING STEPS ===\n");
    printf("Initial state:\n");
    print_state(code, 0, len, used, n);

    for (int i = 0; i < len; i++) {
        int v = -1;

        for (int k = 1; k <= n; k++) {
            if (!used[k] && !is_in_code(code, i, len, k)) {
                v = k;
                break;
            }
        }

        edge_u[edge_count] = v;
        edge_v[edge_count] = code[i];
        edge_count++;

        used[v] = 1;

        printf("Step %d: min vertex not in code v = %d, first code element = %d -> edge (%d, %d)\n",
               i + 1, v, code[i], v, code[i]);
        print_state(code, i + 1, len, used, n);
    }

    // Останнє ребро між двома останніми невикористаними вершинами
    int last1 = -1, last2 = -1;
    for (int k = 1; k <= n; k++) {
        if (!used[k]) {
            if (last1 == -1) {
                last1 = k;
            } else {
                last2 = k;
                break;
            }
        }
    }

    edge_u[edge_count] = last1;
    edge_v[edge_count] = last2;
    edge_count++;

    printf("Final step: remaining vertices %d and %d -> last edge (%d, %d)\n",
           last1, last2, last1, last2);

    printf("\n=== RESULT (TREE EDGES) ===\n");
    printf("E = {");
    for (int i = 0; i < edge_count; i++) {
        printf("(%d, %d)%s", edge_u[i], edge_v[i], (i < edge_count - 1) ? ", " : "");
    }
    printf("}\n");

    return 0;
}