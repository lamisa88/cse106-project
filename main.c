#include <stdio.h>
#include <stdlib.h>
#include "numberTheory.h"
#include "graphTheory.h"

#define STUDENT_ID "2023-3-60-591"

/* ---------- small helpers for printing test results ---------- */

static void testLL(const char *label, long long expected, long long got)
{
    printf("%-34s expected = %-20lld got = %-20lld %s\n",
           label, expected, got, expected == got ? "PASS" : "FAIL");
}

static void testBool(const char *label, bool expected, bool got)
{
    printf("%-34s expected = %-20s got = %-20s %s\n", label,
           expected ? "true" : "false", got ? "true" : "false",
           expected == got ? "PASS" : "FAIL");
}

static void printMatrix(int N, int **m)
{
    int i, j;
    for (i = 0; i < N; i++) {
        for (j = 0; j < N; j++)
            printf("%d ", m[i][j]);
        printf("\n");
    }
}

/* One graph test: build, print, degrees, and the discrete-maths check. */
static void graphTest(int N, int E, int Directed)
{
    int **m = createAdjacencyMatrix(N, E, Directed);
    int u, v, sumDeg = 0, sumIn = 0, sumOut = 0;

    if (m == NULL) {
        printf("createAdjacencyMatrix returned NULL\n");
        return;
    }
    printf("Adjacency matrix (N=%d, E=%d, %s):\n", N, E,
           Directed ? "directed" : "undirected");
    printMatrix(N, m);
    printDegree(N, m, Directed);

    for (u = 0; u < N; u++)
        for (v = 0; v < N; v++) {
            sumOut += m[u][v];
            sumIn  += m[v][u];
        }
    sumDeg = sumOut;

    if (!Directed)
        printf("Check: sum of degrees = %d, 2E = %d -> %s\n",
               sumDeg, 2 * E, sumDeg == 2 * E ? "OK" : "WRONG");
    else
        printf("Check: sum in-degrees = %d, sum out-degrees = %d, E = %d -> %s\n",
               sumIn, sumOut, E, (sumIn == E && sumOut == E) ? "OK" : "WRONG");

    free(m);
}

int main(void)
{
    int i;
    printf("Student ID: %s\n\n", STUDENT_ID);

    /* numberTheory */
    printf("~GCD tests \n");
    testLL("GCD(48, 18)",                 6, GCD(48, 18));
    testLL("GCD(0, 48)",                 48, GCD(0, 48));
    testLL("GCD(10^18, 5*10^17)",  500000000000000000LL,
           GCD(1000000000000000000LL, 500000000000000000LL));
    testLL("GCD(10^18-1, 10^18-2)",       1,
           GCD(999999999999999999LL, 999999999999999998LL));
    testLL("GCD(0, 0)",                   0, GCD(0, 0));

    printf("\n~isPrime tests \n");
    testBool("isPrime(0)",                false, isPrime(0));
    testBool("isPrime(1)",                false, isPrime(1));
    testBool("isPrime(97)",               true,  isPrime(97));
    testBool("isPrime(91) = 7*13",        false, isPrime(91));
    testBool("isPrime(999999999989)",     true,  isPrime(999999999989LL));
    testBool("isPrime(-7)",               false, isPrime(-7));

    printf("\n~nPr tests \n");
    testLL("nPr(10, 0)",                  1, nPr(10, 0));
    testLL("nPr(10, 3)",                720, nPr(10, 3));
    testLL("nPr(20, 20) = 20!",  2432902008176640000LL, nPr(20, 20));
    testLL("nPr(5, 7)  (r > n)",          0, nPr(5, 7));
    testLL("nPr(-1, 2) (invalid)",       -1, nPr(-1, 2));
    testLL("nPr(21, 2) (n too big)",     -1, nPr(21, 2));

    printf("\n~nCr tests \n");
    testLL("nCr(8, 0)",                   1, nCr(8, 0));
    testLL("nCr(8, 8)",                   1, nCr(8, 8));
    testLL("nCr(10, 3)",                120, nCr(10, 3));
    testLL("nCr(52, 5)",            2598960, nCr(52, 5));
    testLL("nCr(60, 30)",  118264581564861424LL, nCr(60, 30));
    testLL("nCr(5, 9)  (r > n)",          0, nCr(5, 9));
    testLL("nCr(10, -2) (invalid)",      -1, nCr(10, -2));
    testLL("nCr(61, 2) (n too big)",     -1, nCr(61, 2));

    /* graphTheory */
    printf("\n~Graph test 1: createGraph(5, 4) \n");
    {
        int **g = createGraph(5, 4);
        if (g == NULL) {
            printf("createGraph returned NULL\n");
        } else {
            for (i = 0; i < 4; i++)
                printf("Edge %d: %d - %d\n", i, g[i][0], g[i][1]);
            free(g);
        }
    }

    printf("\n~Graph test 2: undirected, N=5, E=6 (run 1) \n");
    graphTest(5, 6, 0);
    printf("\n~Graph test 2: undirected, N=5, E=6 (run 2) \n");
    graphTest(5, 6, 0);

    printf("\n~Graph test 3: directed, N=5, E=6 (run 1) \n");
    graphTest(5, 6, 1);
    printf("\n~Graph test 3: directed, N=5, E=6 (run 2) \n");
    graphTest(5, 6, 1);

    printf("\n~Graph test 4: invalid calls \n");
    {
        int **bad = createAdjacencyMatrix(5, 11, 0);   /* max is 10 */
        printf("createAdjacencyMatrix(5, 11, 0) -> %s\n",
               bad == NULL ? "NULL (handled)" : "NOT NULL (wrong!)");
        free(bad);
        printf("createGraph(5, 11) -> %s\n",
               createGraph(5, 11) == NULL ? "NULL (handled)" : "NOT NULL (wrong!)");
        printf("printDegree(0, NULL, 0) prints:\n");
        printDegree(0, NULL, 0);
    }

    return 0;
}
