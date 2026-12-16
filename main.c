/*
 * main.c
 * Test program for the numberTheory and graphTheory libraries.
 * Author : Miftahul Islam Tashfin (2022-3-60-034)
 *
 * Build : gcc -Wall -o program main.c numberTheory.c graphTheory.c
 * Run   : ./program          (all tests)
 *         ./program gcd      (one group: gcd, prime, npr, ncr,
 *                              edgelist, undirected, directed, invalid)
 */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "numberTheory.h"
#include "graphTheory.h"

static int passed = 0, total = 0;

/* Prints one test line: call, expected value, program output, PASS/FAIL. */
static void checkLL(const char *call, long long expected, long long got)
{
    total++;
    if (expected == got) passed++;
    printf("  %-28s expected %-19lld  got %-19lld  %s\n",
           call, expected, got, expected == got ? "PASS" : "FAIL");
}

static void checkBool(const char *call, bool expected, bool got)
{
    total++;
    if (expected == got) passed++;
    printf("  %-28s expected %-19s  got %-19s  %s\n", call,
           expected ? "true" : "false", got ? "true" : "false",
           expected == got ? "PASS" : "FAIL");
}

/* ------------------------- numberTheory tests ------------------------- */

static void testGCD(void)
{
    printf("GCD tests\n");
    checkLL("GCD(48, 18)", 6, GCD(48, 18));
    checkLL("GCD(0, 25)", 25, GCD(0, 25));
    checkLL("GCD(0, 0)", 0, GCD(0, 0));
    checkLL("GCD(10^18 - 10, 10^18 - 20)", 10,
            GCD(999999999999999990LL, 999999999999999980LL));
    checkLL("GCD(10^18, 10^18 - 1)", 1,
            GCD(1000000000000000000LL, 999999999999999999LL));
}

static void testIsPrime(void)
{
    printf("isPrime tests\n");
    checkBool("isPrime(0)", false, isPrime(0));
    checkBool("isPrime(1)", false, isPrime(1));
    checkBool("isPrime(17)", true, isPrime(17));
    checkBool("isPrime(15)", false, isPrime(15));
    checkBool("isPrime(999999999989)", true, isPrime(999999999989LL));
    checkBool("isPrime(1000000000000)", false, isPrime(1000000000000LL));
    checkBool("isPrime(-7)", false, isPrime(-7));
}

static void testNPR(void)
{
    printf("nPr tests\n");
    checkLL("nPr(5, 0)", 1, nPr(5, 0));
    checkLL("nPr(5, 3)", 60, nPr(5, 3));
    checkLL("nPr(20, 20)", 2432902008176640000LL, nPr(20, 20));
    checkLL("nPr(3, 5)   [r > n]", 0, nPr(3, 5));
    checkLL("nPr(21, 2)  [n > 20]", -1, nPr(21, 2));
    checkLL("nPr(-4, 2)  [negative]", -1, nPr(-4, 2));
}

static void testNCR(void)
{
    printf("nCr tests\n");
    checkLL("nCr(10, 0)", 1, nCr(10, 0));
    checkLL("nCr(7, 7)", 1, nCr(7, 7));
    checkLL("nCr(5, 2)", 10, nCr(5, 2));
    checkLL("nCr(60, 30)", 118264581564861424LL, nCr(60, 30));
    checkLL("nCr(4, 6)   [r > n]", 0, nCr(4, 6));
    checkLL("nCr(61, 3)  [n > 60]", -1, nCr(61, 3));
    checkLL("nCr(5, -1)  [negative]", -1, nCr(5, -1));
}

/* ------------------------- graphTheory tests -------------------------- */

static void printMatrix(int N, int **m)
{
    printf("     ");
    for (int v = 0; v < N; v++) printf("%2d ", v);
    printf("\n");
    for (int u = 0; u < N; u++) {
        printf("  %2d ", u);
        for (int v = 0; v < N; v++) printf("%2d ", m[u][v]);
        printf("\n");
    }
}

static void testEdgeList(void)
{
    int N = 5, E = 4;
    printf("Test G1: createGraph(N = %d, E = %d)\n", N, E);
    int **g = createGraph(N, E);
    if (g == NULL) { printf("  createGraph returned NULL\n"); return; }
    for (int i = 0; i < E; i++)
        printf("  Edge %d: %d -- %d\n", i, g[i][0], g[i][1]);
    free(g);                                     /* one block, one free */
}

/* Builds one random graph, prints it, its degrees and the discrete-math check. */
static void runMatrixTest(int N, int E, int Directed, int run)
{
    printf("\n%s graph, N = %d, E = %d (call %d)\n",
           Directed ? "Directed" : "Undirected", N, E, run);
    int **m = createAdjacencyMatrix(N, E, Directed);
    if (m == NULL) { printf("  createAdjacencyMatrix returned NULL\n"); return; }

    printMatrix(N, m);
    printDegree(N, m, Directed);                 /* matrix passed directly */

    int sumOut = 0, sumIn = 0;
    for (int u = 0; u < N; u++)
        for (int v = 0; v < N; v++) { sumOut += m[u][v]; sumIn += m[v][u]; }

    if (Directed)
        printf("  Check: sum in = %d, sum out = %d, E = %d -> %s\n", sumIn, sumOut,
               E, (sumIn == E && sumOut == E) ? "PASS" : "FAIL");
    else
        printf("  Check (handshaking lemma): sum of degrees = %d, 2E = %d -> %s\n",
               sumOut, 2 * E, sumOut == 2 * E ? "PASS" : "FAIL");
    free(m);
}

static void testUndirected(void)
{
    printf("Test G2: createAdjacencyMatrix + printDegree, undirected\n");
    runMatrixTest(5, 6, 0, 1);
    runMatrixTest(5, 6, 0, 2);
}

static void testDirected(void)
{
    printf("Test G3: createAdjacencyMatrix + printDegree, directed\n");
    runMatrixTest(5, 6, 1, 1);
    runMatrixTest(5, 6, 1, 2);
}

static void testInvalid(void)
{
    printf("Test G4: invalid inputs\n");
    int **a = createGraph(5, 11);                /* max for N = 5 is 10 */
    printf("  createGraph(5, 11)                 -> %s\n", a ? "not NULL" : "NULL");
    int **b = createAdjacencyMatrix(5, 21, 1);   /* max directed is 20 */
    printf("  createAdjacencyMatrix(5, 21, 1)    -> %s\n", b ? "not NULL" : "NULL");
    int **c = createAdjacencyMatrix(0, 0, 0);    /* N must be >= 1 */
    printf("  createAdjacencyMatrix(0, 0, 0)     -> %s\n", c ? "not NULL" : "NULL");
    int **d = createAdjacencyMatrix(5, 3, 2);    /* Directed must be 0 or 1 */
    printf("  createAdjacencyMatrix(5, 3, 2)     -> %s\n", d ? "not NULL" : "NULL");
    printf("  printDegree(5, NULL, 0)            -> ");
    printDegree(5, NULL, 0);
    printf("  printDegree(101, NULL, 1)          -> ");
    printDegree(101, NULL, 1);
    free(a); free(b); free(c); free(d);          /* free(NULL) is safe */
}

/* ------------------------------- main --------------------------------- */

int main(int argc, char *argv[])
{
    printf("Student ID: 2022-3-60-034 | Miftahul Islam Tashfin | CSE106\n\n");

    const char *only = (argc > 1) ? argv[1] : "all";
    int all = strcmp(only, "all") == 0;

    if (all || !strcmp(only, "gcd"))        testGCD();
    if (all || !strcmp(only, "prime"))      testIsPrime();
    if (all || !strcmp(only, "npr"))        testNPR();
    if (all || !strcmp(only, "ncr"))        testNCR();
    if (all || !strcmp(only, "edgelist"))   testEdgeList();
    if (all || !strcmp(only, "undirected")) testUndirected();
    if (all || !strcmp(only, "directed"))   testDirected();
    if (all || !strcmp(only, "invalid"))    testInvalid();

    if (total > 0)
        printf("\nChecks passed: %d / %d\n", passed, total);
    return 0;
}
