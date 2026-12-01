#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>

enum { BUCKETS = 10, WIDTH = 10 };

static void InsertionSort(int *a, size_t n)
{
    for (size_t i = 1; i < n; ++i) {
        int value = a[i];
        size_t j = i;
        while (j > 0 && a[j - 1] > value) {
            a[j] = a[j - 1];
            --j;
        }
        a[j] = value;
    }
}

int BucketSort(int *a, size_t n)
{
    if (n > SIZE_MAX / sizeof(*a))
        return 0;

    size_t size[BUCKETS] = {0};
    for (size_t i = 0; i < n; ++i) {
        if (a[i] < 0 || a[i] >= BUCKETS * WIDTH)
            return 0;
        ++size[a[i] / WIDTH];
    }
    if (n < 2)
        return 1;

    int *bucket = malloc(n * sizeof(*bucket));
    if (bucket == NULL)
        return 0;

    size_t start[BUCKETS] = {0};
    size_t next[BUCKETS] = {0};
    for (size_t b = 1; b < BUCKETS; ++b) {
        start[b] = start[b - 1] + size[b - 1];
        next[b] = start[b];
    }
    for (size_t i = 0; i < n; ++i)
        bucket[next[a[i] / WIDTH]++] = a[i];

    for (size_t b = 0; b < BUCKETS; ++b)
        InsertionSort(bucket + start[b], size[b]);
    for (size_t i = 0; i < n; ++i)
        a[i] = bucket[i];

    free(bucket);
    return 1;
}

int main(void)
{
    int a[] = {29, 11, 9, 24, 0, 99, 11};
    size_t n = sizeof(a) / sizeof(a[0]);

    if (!BucketSort(a, n))
        return EXIT_FAILURE;
    for (size_t i = 0; i < n; ++i)
        printf("%d%c", a[i], i + 1 == n ? '\n' : ' ');
    return EXIT_SUCCESS;
}
