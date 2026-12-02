/*
 * mul.c - Matrix multiply C = A * B
 *
 * Each multiply function must have a prototype of the form:
 * void mul(int M, int N, int A[N][M], int B[M][N], int C[N][N]);
 *
 * A multiply function is evaluated by counting the number of misses
 * on a 1KB direct mapped cache with a block size of 32 bytes.
 */
#include <stdio.h>
#include "cachelab.h"

int is_mul(int M, int N, int A[N][M], int B[M][N], int C[N][N]);

/*
 * mul_submit - This is the solution multiply function that you will be
 *     graded on for Part C of the assignment. Do not change the
 *     description string "Multiply submission", as the driver searches
 *     for that string to identify the multiply function to be graded.
 *     C starts out holding garbage, so every element of C must be written.
 */
char mul_submit_desc[] = "Multiply submission";
void mul_submit(int M, int N, int A[N][M], int B[M][N], int C[N][N])
{
    for (int j = 0; j + 7 < N; j += 8) {
        for (int panel = 0; panel < M; panel += 8) {
            for (int i = 0; i < N; ++i) {
                int sum0 = panel == 0 ? 0 : C[i][j];
                int sum1 = panel == 0 ? 0 : C[i][j + 1];
                int sum2 = panel == 0 ? 0 : C[i][j + 2];
                int sum3 = panel == 0 ? 0 : C[i][j + 3];
                int sum4 = panel == 0 ? 0 : C[i][j + 4];
                int sum5 = panel == 0 ? 0 : C[i][j + 5];
                int sum6 = panel == 0 ? 0 : C[i][j + 6];
                int sum7 = panel == 0 ? 0 : C[i][j + 7];
                for (int k = panel; k < M && k < panel + 8; ++k) {
                    int a = A[i][k];
                    sum0 += a * B[k][j];
                    sum1 += a * B[k][j + 1];
                    sum2 += a * B[k][j + 2];
                    sum3 += a * B[k][j + 3];
                    sum4 += a * B[k][j + 4];
                    sum5 += a * B[k][j + 5];
                    sum6 += a * B[k][j + 6];
                    sum7 += a * B[k][j + 7];
                }
                C[i][j] = sum0;
                C[i][j + 1] = sum1;
                C[i][j + 2] = sum2;
                C[i][j + 3] = sum3;
                C[i][j + 4] = sum4;
                C[i][j + 5] = sum5;
                C[i][j + 6] = sum6;
                C[i][j + 7] = sum7;
            }
        }
    }
    for (int j = N - N % 8; j < N; ++j)
        for (int i = 0; i < N; ++i) {
            int sum = 0;
            for (int k = 0; k < M; ++k)
                sum += A[i][k] * B[k][j];
            C[i][j] = sum;
        }
}

/*
 * mul - A simple baseline multiply function, not optimized for the cache.
 */
char mul_desc[] = "Simple i-j-k multiply";
void mul(int M, int N, int A[N][M], int B[M][N], int C[N][N])
{
    int i, j, k, tmp;

    for (i = 0; i < N; i++) {
        for (j = 0; j < N; j++) {
            tmp = 0;
            for (k = 0; k < M; k++)
                tmp += A[i][k] * B[k][j];
            C[i][j] = tmp;
        }
    }
}

/*
 * registerFunctions - This function registers your multiply functions
 *     with the driver. At runtime, the driver will evaluate each of the
 *     registered functions and summarize their performance. This is a
 *     handy way to experiment with different multiply strategies.
 */
void registerFunctions()
{
    /* Register your solution function */
    registerMulFunction(mul_submit, mul_submit_desc);

    /* Register any additional multiply functions */
    registerMulFunction(mul, mul_desc);
}

/*
 * is_mul - This helper function checks if C is the product of A and B.
 *     You can check the correctness of your multiply by calling it
 *     before returning from the multiply function.
 */
int is_mul(int M, int N, int A[N][M], int B[M][N], int C[N][N])
{
    int i, j, k, num;

    for (i = 0; i < N; i++) {
        for (j = 0; j < N; j++) {
            num = 0;
            for (k = 0; k < M; k++)
                num += A[i][k] * B[k][j];
            if (num != C[i][j])
                return 0;
        }
    }
    return 1;
}
