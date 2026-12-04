#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <windows.h>

extern void accel(float in[][3], int out[], size_t size);

#define RUNS 30
#define NSIZES 4

int main(void)
{
    size_t sizes[NSIZES] = {10, 100, 1000, 10000};
    double ms[NSIZES][RUNS];
    int correct[NSIZES];
    LARGE_INTEGER freq, t0, t1;
    QueryPerformanceFrequency(&freq);

    for (int s = 0; s < NSIZES; s++) {
        size_t n = sizes[s];
        float (*in)[3] = malloc(sizeof(float[n][3]));
        int *out = malloc(sizeof(int[n]));
        if (!in || !out) return 1;

        srand(1);
        for (size_t i = 0; i < n; i++) {
            in[i][0] = rand() % 100;                  /* Vi */
            in[i][1] = in[i][0] + 20 + rand() % 150;  /* Vf */
            in[i][2] = 3 + (rand() % 100) / 10.0f;    /* T  */
        }

        accel(in, out, n);

        for (int r = 0; r < RUNS; r++) {
            QueryPerformanceCounter(&t0);
            accel(in, out, n);
            QueryPerformanceCounter(&t1);
            ms[s][r] = (t1.QuadPart - t0.QuadPart) * 1000.0 / freq.QuadPart;
        }

        correct[s] = 1;
        for (size_t i = 0; i < n; i++) {
            int ref = (int)lrintf(((in[i][1] - in[i][0]) * 1000.0f / 3600.0f) / in[i][2]);
            if (ref != out[i]) {
                correct[s] = 0;
                if (i < 5) printf("MISMATCH n=%zu i=%zu asm=%d c=%d\n", n, i, out[i], ref);
            }
        }
        free(in);
        free(out);
    }

    printf("Correctness check:\n");
    for (int s = 0; s < NSIZES; s++)
        printf("  n=%zu: %s\n", sizes[s], correct[s] ? "ALL CORRECT" : "MISMATCH");

    printf("\n|Run|10|100|1000|10000|\n|:-|-|-|-|-|\n");
    for (int r = 0; r < RUNS; r++) {
        printf("|%d|", r + 1);
        for (int s = 0; s < NSIZES; s++) printf("%.6f|", ms[s][r]);
        printf("\n");
    }
    printf("|Avg|");
    for (int s = 0; s < NSIZES; s++) {
        double sum = 0;
        for (int r = 0; r < RUNS; r++) sum += ms[s][r];
        printf("%.6f|", sum / RUNS);
    }
    printf("\n");
    return 0;
}
