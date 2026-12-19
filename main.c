#define __USE_MINGW_ANSI_STDIO 1
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include "numberTheory.h"
#include "graphTheory.h"

#define STUDENT_ID "2026-2-60-259"

static void printBanner(void) {
    printf("\n==========================\n");
    printf("Student ID : %s\n", STUDENT_ID);
    printf("==========================\n");
}

static void clearInputBuffer(void) {
    int ch;
    while ((ch = getchar()) != '\n' && ch != EOF) {
    }
}

static void free2DArray(int **arr, int rows) {
    if (arr == NULL) {
        return;
    }
    for (int i = 0; i < rows; i++) {
        free(arr[i]);
    }
    free(arr);
}

static void printMatrix(int N, int **mat) {
    for (int i = 0; i < N; i++) {
        for (int j = 0; j < N; j++) {
            printf("%d ", mat[i][j]);
        }
        printf("\n");
    }
}

/* ==================== PREDEFINED TESTS ==================== */

static void testGCD(void) {
    printBanner();
    printf("=== Test No. 1: GCD Tests ===\n");
    printf("GCD(48, 18)                                 = %lld  (expected 6)\n", GCD(48, 18));
    printf("GCD(0, 7)                                   = %lld  (expected 7)\n", GCD(0, 7));
    printf("GCD(0, 0)                                   = %lld  (expected 0)\n", GCD(0, 0));
    printf("GCD(999999999999999984, 999999999999999960) = %lld  (expected 24)\n",
           GCD(999999999999999984LL, 999999999999999960LL));
    printf("GCD(999999999999999999, 999999999999999998) = %lld  (expected 1)\n",
           GCD(999999999999999999LL, 999999999999999998LL));
    printf("GCD(-10, 5)                                 = %lld  (expected 5)\n", GCD(-10, 5));
}

static void testIsPrime(void) {
    printBanner();
    printf("=== Test No. 2: isPrime Tests ===\n");
    printf("isPrime(0)            = %d  (expected 0)\n", (int)isPrime(0));
    printf("isPrime(1)            = %d  (expected 0)\n", (int)isPrime(1));
    printf("isPrime(17)           = %d  (expected 1)\n", (int)isPrime(17));
    printf("isPrime(4)            = %d  (expected 0)\n", (int)isPrime(4));
    printf("isPrime(999999999989) = %d  (expected 1)\n", (int)isPrime(999999999989LL));
}

static void testNPr(void) {
    printBanner();
    printf("=== Test No. 3: nPr Tests ===\n");
    printf("nPr(5, 0)             = %lld  (expected 1)\n", nPr(5, 0));
    printf("nPr(5, 3)             = %lld  (expected 60)\n", nPr(5, 3));
    printf("nPr(20, 20)           = %lld  (expected 2432902008176640000)\n", nPr(20, 20));
    printf("nPr(5, 8)  [r > n]    = %lld  (expected 0)\n", nPr(5, 8));
}

static void testNCr(void) {
    printBanner();
    printf("=== Test No. 4: nCr Tests ===\n");
    printf("nCr(10, 0)             = %lld  (expected 1)\n", nCr(10, 0));
    printf("nCr(10, 10)            = %lld  (expected 1)\n", nCr(10, 10));
    printf("nCr(10, 3)             = %lld  (expected 120)\n", nCr(10, 3));
    printf("nCr(60, 30)            = %lld  (expected 118264581564861424)\n", nCr(60, 30));
    printf("nCr(5, 10)  [r > n]    = %lld  (expected 0)\n", nCr(5, 10));
}

static void testCreateGraph(void) {
    printBanner();
    printf("=== Test No. 5: createGraph(5, 4) ===\n");
    int **edges = createGraph(5, 4);
    if (edges == NULL) {
        printf("Failed to create graph.\n");
        return;
    }
    for (int i = 0; i < 4; i++) {
        printf("Edge %d: (%d, %d)\n", i, edges[i][0], edges[i][1]);
    }
    free2DArray(edges, 4);
}

static void testUndirectedMatrix(void) {
    printBanner();
    printf("=== Test No. 6: Undirected Matrix (N=5, E=6) ===\n");
    for (int trial = 1; trial <= 2; trial++) {
        printf("\n[Trial %d]\n", trial);
        int **mat = createAdjacencyMatrix(5, 6, 0);
        if (mat == NULL) {
            printf("Failed to create matrix.\n");
            continue;
        }
        printMatrix(5, mat);
        printDegree(5, mat, 0);

        int degreeSum = 0;
        for (int i = 0; i < 5; i++) {
            for (int j = 0; j < 5; j++) {
                degreeSum += mat[i][j];
            }
        }
        printf("Handshaking Lemma Check: Sum(deg) = %d, 2E = %d -> %s\n",
               degreeSum, 2 * 6, (degreeSum == 2 * 6) ? "VERIFIED" : "FAILED");
        free2DArray(mat, 5);
    }
}

static void testDirectedMatrix(void) {
    printBanner();
    printf("=== Test No. 7: Directed Matrix (N=5, E=6) ===\n");
    for (int trial = 1; trial <= 2; trial++) {
        printf("\n[Trial %d]\n", trial);
        int **dmat = createAdjacencyMatrix(5, 6, 1);
        if (dmat == NULL) {
            printf("Failed to create matrix.\n");
            continue;
        }
        printMatrix(5, dmat);
        printDegree(5, dmat, 1);

        int inSum = 0, outSum = 0;
        for (int i = 0; i < 5; i++) {
            for (int j = 0; j < 5; j++) {
                outSum += dmat[i][j];
                inSum += dmat[j][i];
            }
        }
        printf("Directed Degree Sum Check: Sum(in) = %d, Sum(out) = %d, E = %d -> %s\n",
               inSum, outSum, 6, (inSum == 6 && outSum == 6) ? "VERIFIED" : "FAILED");
        free2DArray(dmat, 5);
    }
}

static void testGraphInvalid(void) {
    printBanner();
    printf("=== Test No. 8: Invalid Graph Tests ===\n");

    int **bad1 = createGraph(5, 15);
    printf("createGraph(5, 15)              -> %s (expected NULL)\n",
           (bad1 == NULL) ? "NULL (Handled safely)" : "NON-NULL");

    int **bad2 = createAdjacencyMatrix(5, 25, 1);
    printf("createAdjacencyMatrix(5, 25, 1) -> %s (expected NULL)\n",
           (bad2 == NULL) ? "NULL (Handled safely)" : "NON-NULL");

    int **bad3 = createAdjacencyMatrix(5, 4, 2);
    printf("createAdjacencyMatrix(5, 4, 2)  -> %s (expected NULL)\n",
           (bad3 == NULL) ? "NULL (Handled safely)" : "NON-NULL");

    printf("printDegree(5, NULL, 0)         -> ");
    printDegree(5, NULL, 0);
}

/* ==================== MAIN MENU ==================== */

int main(void) {
    int choice = -1;
    srand((unsigned int)time(NULL));

    printBanner();

    while (choice != 0) {
        printf("\n--- Main Test Menu ---\n");
        printf("1. Test No. 1 - GCD(a, b)\n");
        printf("2. Test No. 2 - isPrime(n)\n");
        printf("3. Test No. 3 - nPr(n, r)\n");
        printf("4. Test No. 4 - nCr(n, r)\n");
        printf("5. Test No. 5 - createGraph(5, 4)\n");
        printf("6. Test No. 6 - Undirected Matrix & printDegree (2 trials)\n");
        printf("7. Test No. 7 - Directed Matrix & printDegree (2 trials)\n");
        printf("8. Test No. 8 - Invalid Graph Tests\n");
        printf("0. Exit\n");
        printf("Select option: ");

        if (scanf("%d", &choice) != 1) {
            clearInputBuffer();
            printf("Invalid input. Please enter a number 0-8.\n");
            continue;
        }

        switch (choice) {
            case 1: testGCD(); break;
            case 2: testIsPrime(); break;
            case 3: testNPr(); break;
            case 4: testNCr(); break;
            case 5: testCreateGraph(); break;
            case 6: testUndirectedMatrix(); break;
            case 7: testDirectedMatrix(); break;
            case 8: testGraphInvalid(); break;
            case 0: break;
            default: printf("Please select a valid option (0-8).\n"); break;
        }
    }

    return 0;
}