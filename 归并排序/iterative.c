#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

int MergeSortIterative(int *a, size_t n)
{
    if (n < 2)
        return 1;
    if (n > SIZE_MAX / sizeof(*a))
        return 0;

    int *tmp = malloc(n * sizeof(*tmp));
    if (tmp == NULL)
        return 0;

    for (size_t gap = 1; gap < n; ) {
        for (size_t begin1 = 0; begin1 < n; ) {
            size_t end1 = n - begin1 < gap ? n : begin1 + gap;
            size_t begin2 = end1;
            size_t end2 = n - begin2 < gap ? n : begin2 + gap;
            size_t i = begin1;
            size_t j = begin2;
            size_t k = begin1;

            while (i < end1 && j < end2) {
                if (a[i] <= a[j])
                    tmp[k++] = a[i++];
                else
                    tmp[k++] = a[j++];
            }
            while (i < end1)
                tmp[k++] = a[i++];
            while (j < end2)
                tmp[k++] = a[j++];

            begin1 = end2;
        }
        memcpy(a, tmp, n * sizeof(*a));
        if (gap >= n - gap)
            break;
        gap *= 2;
    }

    free(tmp);
    return 1;
}

int main(void)
{
    int a[] = {7, 4, 6, 2, 9, 1, 5};
    size_t n = sizeof(a) / sizeof(a[0]);

    if (!MergeSortIterative(a, n))
        return EXIT_FAILURE;
    for (size_t i = 0; i < n; ++i)
        printf("%d%c", a[i], i + 1 == n ? '\n' : ' ');
    return EXIT_SUCCESS;
}
