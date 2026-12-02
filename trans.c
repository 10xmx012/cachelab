/*
 * trans.c - Matrix transpose B = A^T
 *
 * Each transpose function must have a prototype of the form:
 * void trans(int M, int N, int A[N][M], int B[M][N]);
 *
 * A transpose function is evaluated by counting the number of misses
 * on a 1KB direct mapped cache with a block size of 32 bytes.
 */
#include <stdio.h>
#include "cachelab.h"

int is_transpose(int M, int N, int A[N][M], int B[M][N]);

/*
 * transpose_submit - This is the solution transpose function that you
 *     will be graded on for Part B of the assignment. Do not change
 *     the description string "Transpose submission", as the driver
 *     searches for that string to identify the transpose function to
 *     be graded.
 */
char transpose_submit_desc[] = "Transpose submission";
void transpose_submit(int M, int N, int A[N][M], int B[M][N])
{
    if ((M == 32 && N == 32) || (M == 64 && N == 64)) {
        int v0, v1, v2, v3, v4, v5, v6, v7;
        for (int r = 0; r < N; r += 8) {
            for (int c = 0; c < M; c += 8) {
                /* For 64 columns, stage the upper-right quadrant in B. */
                for (int i = r; i < r + (M == 64 ? 4 : 8); ++i) {
                    v0 = A[i][c];
                    v1 = A[i][c + 1];
                    v2 = A[i][c + 2];
                    v3 = A[i][c + 3];
                    v4 = A[i][c + 4];
                    v5 = A[i][c + 5];
                    v6 = A[i][c + 6];
                    v7 = A[i][c + 7];
                    B[c][i] = v0;
                    B[c + 1][i] = v1;
                    B[c + 2][i] = v2;
                    B[c + 3][i] = v3;
                    if (M == 64) {
                        B[c][i + 4] = v4;
                        B[c + 1][i + 4] = v5;
                        B[c + 2][i + 4] = v6;
                        B[c + 3][i + 4] = v7;
                    } else {
                        B[c + 4][i] = v4;
                        B[c + 5][i] = v5;
                        B[c + 6][i] = v6;
                        B[c + 7][i] = v7;
                    }
                }
                if (M == 64) {
                    for (int j = c; j < c + 4; ++j) {
                        v0 = B[j][r + 4];
                        v1 = B[j][r + 5];
                        v2 = B[j][r + 6];
                        v3 = B[j][r + 7];
                        v4 = A[r + 4][j];
                        v5 = A[r + 5][j];
                        v6 = A[r + 6][j];
                        v7 = A[r + 7][j];
                        B[j][r + 4] = v4;
                        B[j][r + 5] = v5;
                        B[j][r + 6] = v6;
                        B[j][r + 7] = v7;
                        B[j + 4][r] = v0;
                        B[j + 4][r + 1] = v1;
                        B[j + 4][r + 2] = v2;
                        B[j + 4][r + 3] = v3;
                    }
                    for (int i = r + 4; i < r + 8; ++i) {
                        v0 = A[i][c + 4];
                        v1 = A[i][c + 5];
                        v2 = A[i][c + 6];
                        v3 = A[i][c + 7];
                        B[c + 4][i] = v0;
                        B[c + 5][i] = v1;
                        B[c + 6][i] = v2;
                        B[c + 7][i] = v3;
                    }
                }
            }
        }
        return;
    }
    for (int r = 0; r < N; r += 16)
        for (int c = 0; c < M; c += 16)
            for (int i = r; i < N && i < r + 16; ++i)
                for (int j = c; j < M && j < c + 16; ++j)
                    B[j][i] = A[i][j];
}

/*
 * You can define additional transpose functions below. We've defined
 * a simple one below to help you get started.
 */

/*
 * trans - A simple baseline transpose function, not optimized for the cache.
 */
char trans_desc[] = "Simple row-wise scan transpose";
void trans(int M, int N, int A[N][M], int B[M][N])
{
    int i, j, tmp;

    for (i = 0; i < N; i++) {
        for (j = 0; j < M; j++) {
            tmp = A[i][j];
            B[j][i] = tmp;
        }
    }

}

/*
 * registerFunctions - This function registers your transpose
 *     functions with the driver.  At runtime, the driver will
 *     evaluate each of the registered functions and summarize their
 *     performance. This is a handy way to experiment with different
 *     transpose strategies.
 */
void registerFunctions()
{
    /* Register your solution function */
    registerTransFunction(transpose_submit, transpose_submit_desc);

    /* Register any additional transpose functions */
    registerTransFunction(trans, trans_desc);

}

/*
 * is_transpose - This helper function checks if B is the transpose of
 *     A. You can check the correctness of your transpose by calling
 *     it before returning from the transpose function.
 */
int is_transpose(int M, int N, int A[N][M], int B[M][N])
{
    int i, j;

    for (i = 0; i < N; i++) {
        for (j = 0; j < M; ++j) {
            if (A[i][j] != B[j][i]) {
                return 0;
            }
        }
    }
    return 1;
}

