#ifndef GRAPHTHEORY_H
#define GRAPHTHEORY_H

/*
 * createGraph - builds a random undirected graph as an edge list.
 * Parameters : N - number of nodes (nodes are 0 .. N-1),
 *              E - number of edges.
 * Returns    : an E x 2 array; row i holds the two end nodes of edge i,
 *              so g[i][0] and g[i][1]. No self-loops, no repeated edges.
 *              Returns NULL if the input is outside the limits
 *              or memory runs out.
 * Limits     : 1 <= N <= 100, 0 <= E <= N*(N-1)/2
 * Memory     : the result lives in ONE block; release it with free(g).
 *              If E = 0 a valid empty array is returned (not NULL).
 */
int **createGraph(int N, int E);

/*
 * createAdjacencyMatrix - builds a random graph as an adjacency matrix.
 * Parameters : N        - number of nodes,
 *              E        - number of edges,
 *              Directed - 1 for a directed graph, 0 for undirected.
 * Returns    : an N x N matrix m; m[u][v] is 1 if there is an edge
 *              from u to v, otherwise 0. Undirected matrices are
 *              symmetric. No self-loops, no repeated edges.
 *              Returns NULL if the input is outside the limits
 *              or memory runs out.
 * Limits     : 1 <= N <= 100, Directed is 0 or 1,
 *              0 <= E <= N*(N-1)/2 (undirected) or N*(N-1) (directed).
 * Memory     : the result lives in ONE block; release it with free(m).
 */
int **createAdjacencyMatrix(int N, int E, int Directed);

/*
 * printDegree - prints the degree of every node, one line per node.
 * Parameters : N         - number of nodes,
 *              adjMatrix - the N x N matrix from createAdjacencyMatrix,
 *              Directed  - 0 (undirected) or 1 (directed).
 * Returns    : nothing (void). Prints an error message if N is outside
 *              1..100, adjMatrix is NULL, or Directed is not 0 or 1.
 * Output     : "Node 0: degree = 2"                       (undirected)
 *              "Node 0: in-degree = 1, out-degree = 2"    (directed)
 */
void printDegree(int N, int **adjMatrix, int Directed);

#endif /* GRAPHTHEORY_H */
