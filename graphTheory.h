/*
 * graphTheory.h
 * Random-graph library for CSE106 (Discrete Mathematics).
 * Author : Miftahul Islam Tashfin (2022-3-60-034)
 *
 * Nodes are numbered 0, 1, ..., N-1. Every edge is chosen at random,
 * with no self-loops and no repeated edges.
 *
 * Memory: each returned 2D array is ONE block from malloc. Free it with
 * a single call:  free(ptr);   Never free the rows one by one.
 *
 * Random numbers: the library seeds rand() itself, once, on the first
 * call to createGraph or createAdjacencyMatrix. The user does not need
 * to call srand().
 */
#ifndef GRAPH_THEORY_H
#define GRAPH_THEORY_H

/*
 * createGraph - random undirected graph as an edge list.
 * Parameters : N - number of nodes; E - number of edges.
 * Returns    : an E x 2 int array; row i = {u, v} with u < v.
 *              NULL if an input is outside its limits (or memory runs out).
 * Limits     : 1 <= N <= 100; 0 <= E <= N(N-1)/2.
 */
int **createGraph(int N, int E);

/*
 * createAdjacencyMatrix - random graph as an adjacency matrix.
 * Parameters : N - number of nodes; E - number of edges;
 *              Directed - 1 for directed, 0 for undirected.
 * Returns    : an N x N int matrix; [u][v] = 1 if there is an edge
 *              from u to v, otherwise 0. Undirected matrices are symmetric.
 *              NULL if an input is outside its limits (or memory runs out).
 * Limits     : 1 <= N <= 100; Directed is 0 or 1;
 *              0 <= E <= N(N-1)/2 if undirected, N(N-1) if directed.
 */
int **createAdjacencyMatrix(int N, int E, int Directed);

/*
 * printDegree - prints the degree of every node, one line per node.
 * Parameters : N - number of nodes; adjMatrix - N x N adjacency matrix
 *              (for example from createAdjacencyMatrix); Directed - 0 or 1.
 * Returns    : nothing. Undirected: "Node i: degree = d".
 *              Directed: "Node i: in-degree = a, out-degree = b".
 *              Prints an error message instead if an input is invalid.
 * Limits     : same as createAdjacencyMatrix.
 */
void printDegree(int N, int **adjMatrix, int Directed);

#endif /* GRAPH_THEORY_H */
