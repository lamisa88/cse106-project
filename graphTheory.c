#include "graphTheory.h"
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_NODES 100

/* Seed the random number generator exactly once, the first time any
   graph function is called. */
static void seedOnce(void)
{
    static int seeded = 0;
    if (!seeded) {
        srand((unsigned int)time(NULL) ^ (unsigned int)clock());
        seeded = 1;
    }
}

/* Largest number of edges allowed for N nodes. */
static long maxEdges(int N, int Directed)
{
    long pairs = (long)N * (N - 1);      /* ordered pairs (u, v), u != v */
    return Directed ? pairs : pairs / 2;
}

/* Choose E different random edges and store them in us[] and vs[].
   Method: list EVERY possible edge (no self-loops, each only once),
   then do a partial random shuffle and keep the first E.
   This can never repeat an edge and always finishes.
   Returns 1 on success, 0 if memory ran out. */
static int pickEdges(int N, int E, int Directed, int *us, int *vs)
{
    long total = maxEdges(N, Directed);
    long k = 0, i;
    int u, v;
    int *allU = malloc((size_t)total * sizeof(int) + 1);
    int *allV = malloc((size_t)total * sizeof(int) + 1);

    if (allU == NULL || allV == NULL) {
        free(allU);
        free(allV);
        return 0;
    }

    for (u = 0; u < N; u++) {
        for (v = 0; v < N; v++) {
            if (u == v) continue;                 /* no self-loops   */
            if (!Directed && u > v) continue;     /* (v,u) = (u,v)   */
            allU[k] = u;
            allV[k] = v;
            k++;
        }
    }

    for (i = 0; i < E; i++) {                     /* partial shuffle */
        long j = i + rand() % (total - i);
        int tu = allU[i], tv = allV[i];
        allU[i] = allU[j];  allV[i] = allV[j];
        allU[j] = tu;       allV[j] = tv;

        us[i] = allU[i];
        vs[i] = allV[i];
        if (!Directed && rand() % 2) {            /* random direction */
            int t = us[i]; us[i] = vs[i]; vs[i] = t;
        }
    }

    free(allU);
    free(allV);
    return 1;
}

int **createGraph(int N, int E)
{
    int **g;
    int *data, *us, *vs;
    int i;
    size_t rows = (E > 0) ? (size_t)E : 1;

    if (N < 1 || N > MAX_NODES || E < 0 || E > maxEdges(N, 0))
        return NULL;

    seedOnce();

    us = malloc(rows * sizeof(int));
    vs = malloc(rows * sizeof(int));
    /* ONE block: first E row pointers, then the E*2 numbers. */
    g = malloc(rows * sizeof(int *) + rows * 2 * sizeof(int));
    if (us == NULL || vs == NULL || g == NULL ||
        !pickEdges(N, E, 0, us, vs)) {
        free(us);
        free(vs);
        free(g);
        return NULL;
    }

    data = (int *)(g + rows);
    for (i = 0; i < E; i++) {
        g[i] = data + 2 * i;
        g[i][0] = us[i];
        g[i][1] = vs[i];
    }

    free(us);
    free(vs);
    return g;
}

int **createAdjacencyMatrix(int N, int E, int Directed)
{
    int **m;
    int *data, *us, *vs;
    int i;
    size_t rows = (E > 0) ? (size_t)E : 1;

    if (N < 1 || N > MAX_NODES || (Directed != 0 && Directed != 1) ||
        E < 0 || E > maxEdges(N, Directed))
        return NULL;

    seedOnce();

    us = malloc(rows * sizeof(int));
    vs = malloc(rows * sizeof(int));
    /* ONE block: N row pointers, then N*N numbers. */
    m = malloc((size_t)N * sizeof(int *) + (size_t)N * N * sizeof(int));
    if (us == NULL || vs == NULL || m == NULL ||
        !pickEdges(N, E, Directed, us, vs)) {
        free(us);
        free(vs);
        free(m);
        return NULL;
    }

    data = (int *)(m + N);
    for (i = 0; i < N * N; i++)
        data[i] = 0;                              /* start with no edges */
    for (i = 0; i < N; i++)
        m[i] = data + (size_t)i * N;

    for (i = 0; i < E; i++) {
        m[us[i]][vs[i]] = 1;
        if (!Directed)
            m[vs[i]][us[i]] = 1;                  /* keep it symmetric */
    }

    free(us);
    free(vs);
    return m;
}

void printDegree(int N, int **adjMatrix, int Directed)
{
    int u, v;

    if (N < 1 || N > MAX_NODES || adjMatrix == NULL ||
        (Directed != 0 && Directed != 1)) {
        printf("Error: invalid input to printDegree "
               "(need 1 <= N <= 100, a non-NULL matrix, Directed 0 or 1).\n");
        return;
    }

    for (u = 0; u < N; u++) {
        int out = 0, in = 0;
        for (v = 0; v < N; v++) {
            if (adjMatrix[u][v] != 0) out++;      /* row sum    */
            if (adjMatrix[v][u] != 0) in++;       /* column sum */
        }
        if (Directed)
            printf("Node %d: in-degree = %d, out-degree = %d\n", u, in, out);
        else
            printf("Node %d: degree = %d\n", u, out);
    }
}
