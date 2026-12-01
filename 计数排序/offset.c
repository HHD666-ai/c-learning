#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>

static int CountSortOffset(int *a, size_t n)
{
    if (n < 2)
        return 1;

    int min = a[0], max = a[0];
    for (size_t i = 1; i < n; ++i) {
        if (a[i] < min)
            min = a[i];
        if (a[i] > max)
            max = a[i];
    }

    uint64_t range = (uint64_t)((int64_t)max - min) + 1;
    if (range > SIZE_MAX / sizeof(size_t))
        return 0;
    size_t *count = calloc((size_t)range, sizeof(*count));
    if (count == NULL)
        return 0;

    for (size_t i = 0; i < n; ++i)
        ++count[(size_t)((int64_t)a[i] - min)];

    size_t out = 0;
    for (size_t i = 0; i < (size_t)range; ++i) {
        for (size_t left = count[i]; left > 0; --left)
            a[out++] = (int)((int64_t)min + (int64_t)i);
    }
    free(count);
    return 1;
}

int main(void)
{
    int a[] = {-2, 1, -2, 0};
    size_t n = sizeof(a) / sizeof(a[0]);
    if (!CountSortOffset(a, n))
        return EXIT_FAILURE;
    for (size_t i = 0; i < n; ++i)
        printf("%d%c", a[i], i + 1 == n ? '\n' : ' ');
    return EXIT_SUCCESS;
}
