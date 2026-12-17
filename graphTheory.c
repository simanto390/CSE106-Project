#include "graphTheory.h"
#include <stdlib.h>
#include <stdio.h>
#include <stdbool.h>

int** createGraph(int N, int E) {
    if (N < 1 || N > 100) return NULL;
    if (E < 0 || (long long)E > (long long)N * (N - 1) / 2) return NULL;

    int allocSize = E > 0 ? E : 1;
    int** edges = malloc((size_t)allocSize * sizeof(int*));
    if (!edges) return NULL;
    for (int i = 0; i < E; i++) {
        edges[i] = malloc(2 * sizeof(int));
        if (!edges[i]) {
            for (int j = 0; j < i; j++) free(edges[j]);
            free(edges);
            return NULL;
        }
    }
    if (E == 0) return edges;

    bool* used = calloc((size_t)N * (size_t)N, sizeof(bool));
    if (!used) {
        for (int i = 0; i < E; i++) free(edges[i]);
        free(edges);
        return NULL;
    }

    int count = 0;
    while (count < E) {
        int u = rand() % N;
        int v = rand() % N;
        if (u == v) continue;                       /* no self-loop */
        int a = u < v ? u : v;
        int b = u < v ? v : u;
        if (used[a * N + b]) continue;              /* no duplicate */
        used[a * N + b] = true;
        edges[count][0] = u;
        edges[count][1] = v;
        count++;
    }
    free(used);
    return edges;
}

int** createAdjacencyMatrix(int N, int E, int Directed) {
    if (N < 1 || N > 100) return NULL;
    if (Directed != 0 && Directed != 1) return NULL;
    long long maxE = Directed ? (long long)N * (N - 1)
                              : (long long)N * (N - 1) / 2;
    if (E < 0 || E > maxE) return NULL;

    int** mat = malloc((size_t)N * sizeof(int*));
    if (!mat) return NULL;
    for (int i = 0; i < N; i++) {
        mat[i] = calloc((size_t)N, sizeof(int));
        if (!mat[i]) {
            for (int j = 0; j < i; j++) free(mat[j]);
            free(mat);
            return NULL;
        }
    }

    int count = 0;
    while (count < E) {
        int u = rand() % N;
        int v = rand() % N;
        if (u == v) continue;
        if (Directed) {
            if (mat[u][v]) continue;
            mat[u][v] = 1;
        } else {
            if (mat[u][v]) continue;                 /* symmetric */
            mat[u][v] = 1;
            mat[v][u] = 1;
        }
        count++;
    }
    return mat;
}

void printDegree(int N, int** adjMatrix, int Directed) {
    if (N < 1 || N > 100) {
        printf("Error: invalid N (must be 1..100)\n");
        return;
    }
    if (adjMatrix == NULL) {
        printf("Error: adjacency matrix is NULL\n");
        return;
    }
    if (Directed != 0 && Directed != 1) {
        printf("Error: Directed must be 0 or 1\n");
        return;
    }
    if (Directed == 0) {
        for (int i = 0; i < N; i++) {
            int deg = 0;
            for (int j = 0; j < N; j++) deg += adjMatrix[i][j];
            printf("Node %d: degree = %d\n", i, deg);
        }
    } else {
        for (int i = 0; i < N; i++) {
            int in = 0, out = 0;
            for (int j = 0; j < N; j++) {
                out += adjMatrix[i][j];
                in  += adjMatrix[j][i];
            }
            printf("Node %d: in-degree = %d, out-degree = %d\n", i, in, out);
        }
    }
}
