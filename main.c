#include <stdio.h>
#include <stdlib.h>

extern void accel(float in[][3], int out[], size_t size);

int main(int argc, char const *argv[])
{
    size_t size;

    scanf("%zu", &size);

    float (*in)[3] = malloc(sizeof(float[size][3]));
    int *out = malloc(sizeof(int[size]));

    if (in == NULL || out == NULL)
        return 1;

    for (size_t i = 0; i < size; i++)
        scanf("%f %f %f", &in[i][0], &in[i][1], &in[i][2]);

    accel(in, out, size);

    for (size_t i = 0; i < size; i++)
        printf("%d\n", out[i]);

    free(in);
    free(out);

    return 0;
}
