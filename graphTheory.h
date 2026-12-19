#ifndef graphTheory_h
#define graphTheory_h

/*
 * createGraph: random simple undirected graph as an E x 2 edge list (int **).
 * Parameters: N (1..100), E (0..N*(N-1)/2). No self-loops or duplicates.
 * Returns: int ** (NULL on invalid input or alloc failure); free rows, then array.
 */
int **createGraph(int N, int E);

/*
 * createAdjacencyMatrix: random simple graph as an N x N matrix (int **).
 * Parameters: N (1..100), Directed (0 = undirected/symmetric, 1 = directed),
 * E (0..N*(N-1)/2 undirected; 0..N*(N-1) directed).
 * Returns: [u][v] = 1 if edge u->v exists, else 0 (NULL on bad input/alloc); free N rows, then array.
 */

int **createAdjacencyMatrix(int N, int E, int Directed);

/*
 * printDegree: prints each node's degree (one per line).
 * Parameters: N (1..100), adjMatrix (non-NULL N x N from createAdjacencyMatrix), Directed (0 or 1).
 * Returns: void (prints error on invalid input).
 */
void printDegree(int N, int **adjMatrix, int Directed);

#endif /* graphTheory_h */
