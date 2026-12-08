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
    int i, j, k, r, u;
    int a[8], b[8];
    for (i = 0; i < N; i += 8) {
        for (j = 0; j < N; j += 8) {
            for (r = 0; r < 8; r++) {
                for (u = 0; u < 8; u++) {
                    C[i+r][j+u] = 0;
                }
            }
            for (k = 0; k < M; k++) {
                a[0] = A[i+0][k];
                a[1] = A[i+1][k];
                a[2] = A[i+2][k];
                a[3] = A[i+3][k];
                a[4] = A[i+4][k];
                a[5] = A[i+5][k];
                a[6] = A[i+6][k];
                a[7] = A[i+7][k];
                b[0] = B[k][j+0];
                b[1] = B[k][j+1];
                b[2] = B[k][j+2];
                b[3] = B[k][j+3];
                b[4] = B[k][j+4];
                b[5] = B[k][j+5];
                b[6] = B[k][j+6];
                b[7] = B[k][j+7];
                for (r = 0; r < 8; r++) {
                    for (u = 0; u < 8; u++) {
                        C[i+r][j+u] += a[r] * b[u];
                    }
                }
            }
        }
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
