/*
 * graphTheory.c
 * Bodies of the functions declared in graphTheory.h.
 * Author : Miftahul Islam Tashfin (2022-3-60-034)
 */
#include "graphTheory.h"

#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_NODES 100

/* ---------- private helpers (not in the header) ---------- */

/* Seeds rand() once per program run, the first time a graph is made. */
static void seedOnce(void)
{
    static int seeded = 0;
    if (!seeded) {
        srand((unsigned)time(NULL) ^ ((unsigned)clock() << 16));
        seeded = 1;
    }
}

/* Random integer in 0..limit-1. Two rand() calls are combined so that
 * the range is wide enough even where RAND_MAX is only 32767 (Windows). */
static int randomBelow(int limit)
{
    unsigned long r = (unsigned long)rand() * ((unsigned long)RAND_MAX + 1UL)
                    + (unsigned long)rand();
    return (int)(r % (unsigned long)limit);
}

/*
 * Allocates a rows x cols int array as ONE memory block:
 *   [ rows row-pointers ][ rows*cols ints ]
 * Each pointer is set to the start of its row, so the caller can write
 * a[i][j], and the whole array is released with one free(a).
 * If zeroFill is non-zero, every int starts at 0.
 */
static int **allocate2D(int rows, int cols, int zeroFill)
{
    size_t cells = (size_t)rows * (size_t)cols;
    size_t bytes = (size_t)rows * sizeof(int *) + cells * sizeof(int);
    if (bytes == 0) bytes = 1;                  /* E = 0 still gives a valid pointer */

    int **a = zeroFill ? calloc(1, bytes) : malloc(bytes);
    if (a == NULL) return NULL;

    int *data = (int *)(a + rows);              /* ints start after the pointers */
    for (int i = 0; i < rows; i++)
        a[i] = data + (size_t)i * cols;
    return a;
}

/*
 * Picks E different edges uniformly at random and writes them to edges[][2].
 * All possible edges are listed first (u < v for undirected, u != v for
 * directed), then a partial Fisher-Yates shuffle moves E random ones to the
 * front. Because each candidate appears once in the list, no edge can repeat
 * and no self-loop can appear, and the loop always ends after exactly E steps.
 * Returns 1 on success, 0 if memory runs out.
 */
static int pickRandomEdges(int N, int E, int directed, int **edges)
{
    int total = directed ? N * (N - 1) : N * (N - 1) / 2;
    if (total == 0) return 1;                   /* N = 1: no edge possible, E is 0 */

    int *candU = malloc((size_t)total * sizeof(int));
    int *candV = malloc((size_t)total * sizeof(int));
    if (candU == NULL || candV == NULL) {
        free(candU);
        free(candV);
        return 0;
    }

    int count = 0;
    for (int u = 0; u < N; u++)
        for (int v = directed ? 0 : u + 1; v < N; v++)
            if (u != v) {
                candU[count] = u;
                candV[count] = v;
                count++;
            }

    for (int i = 0; i < E; i++) {
        int j = i + randomBelow(total - i);     /* random position in i..total-1 */
        int tu = candU[i]; candU[i] = candU[j]; candU[j] = tu;
        int tv = candV[i]; candV[i] = candV[j]; candV[j] = tv;
        edges[i][0] = candU[i];
        edges[i][1] = candV[i];
    }

    free(candU);
    free(candV);
    return 1;
}

static int maxEdges(int N, int directed)
{
    return directed ? N * (N - 1) : N * (N - 1) / 2;
}

/* ---------- public functions ---------- */

int **createGraph(int N, int E)
{
    if (N < 1 || N > MAX_NODES) return NULL;
    if (E < 0 || E > maxEdges(N, 0)) return NULL;

    seedOnce();

    int **edges = allocate2D(E, 2, 0);
    if (edges == NULL) return NULL;

    if (!pickRandomEdges(N, E, 0, edges)) {
        free(edges);
        return NULL;
    }
    return edges;
}

int **createAdjacencyMatrix(int N, int E, int Directed)
{
    if (N < 1 || N > MAX_NODES) return NULL;
    if (Directed != 0 && Directed != 1) return NULL;
    if (E < 0 || E > maxEdges(N, Directed)) return NULL;

    seedOnce();

    int **matrix = allocate2D(N, N, 1);         /* all entries start at 0 */
    if (matrix == NULL) return NULL;

    int **edges = allocate2D(E, 2, 0);          /* temporary edge list */
    if (edges == NULL || !pickRandomEdges(N, E, Directed, edges)) {
        free(edges);
        free(matrix);
        return NULL;
    }

    for (int i = 0; i < E; i++) {
        int u = edges[i][0], v = edges[i][1];
        matrix[u][v] = 1;
        if (!Directed)
            matrix[v][u] = 1;                   /* keeps the matrix symmetric */
    }

    free(edges);
    return matrix;
}

void printDegree(int N, int **adjMatrix, int Directed)
{
    if (N < 1 || N > MAX_NODES) {
        printf("Error: N must be between 1 and %d (got %d).\n", MAX_NODES, N);
        return;
    }
    if (Directed != 0 && Directed != 1) {
        printf("Error: Directed must be 0 or 1 (got %d).\n", Directed);
        return;
    }
    if (adjMatrix == NULL) {
        printf("Error: adjacency matrix is NULL.\n");
        return;
    }

    /* Check the matrix before using it: 0/1 entries, no self-loops,
     * symmetric when undirected. */
    for (int u = 0; u < N; u++) {
        if (adjMatrix[u] == NULL) {
            printf("Error: row %d of the adjacency matrix is NULL.\n", u);
            return;
        }
    }
    for (int u = 0; u < N; u++) {
        for (int v = 0; v < N; v++) {
            int x = adjMatrix[u][v];
            if (x != 0 && x != 1) {
                printf("Error: entry [%d][%d] must be 0 or 1.\n", u, v);
                return;
            }
            if (u == v && x != 0) {
                printf("Error: self-loop at node %d.\n", u);
                return;
            }
            if (!Directed && x != adjMatrix[v][u]) {
                printf("Error: matrix not symmetric at [%d][%d].\n", u, v);
                return;
            }
        }
    }

    for (int u = 0; u < N; u++) {
        int out = 0, in = 0;
        for (int v = 0; v < N; v++) {
            out += adjMatrix[u][v];             /* row u: edges leaving u   */
            in  += adjMatrix[v][u];             /* column u: edges entering */
        }
        if (Directed)
            printf("Node %d: in-degree = %d, out-degree = %d\n", u, in, out);
        else
            printf("Node %d: degree = %d\n", u, out);
    }
}
