#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

int RadixSort(unsigned int *a, size_t n)
{
    if (n < 2)
        return 1;
    if (n > SIZE_MAX / sizeof(*a))
        return 0;

    unsigned int max = a[0];
    for (size_t i = 1; i < n; ++i) {
        if (a[i] > max)
            max = a[i];
    }
    if (max == 0)
        return 1;

    unsigned int *tmp = malloc(n * sizeof(*tmp));
    if (tmp == NULL)
        return 0;

    for (unsigned int exp = 1; ; exp *= 10) {
        size_t end[10] = {0};
        for (size_t i = 0; i < n; ++i)
            ++end[a[i] / exp % 10];
        for (size_t d = 1; d < 10; ++d)
            end[d] += end[d - 1];

        for (size_t i = n; i > 0; --i) {
            unsigned int value = a[i - 1];
            unsigned int digit = value / exp % 10;
            tmp[--end[digit]] = value;
        }
        memcpy(a, tmp, n * sizeof(*a));

        if (exp > max / 10)
            break;
    }

    free(tmp);
    return 1;
}

int main(void)
{
    unsigned int a[] = {170, 45, 75, 90, 802, 24, 2, 66, 0};
    size_t n = sizeof(a) / sizeof(a[0]);

    if (!RadixSort(a, n))
        return EXIT_FAILURE;
    for (size_t i = 0; i < n; ++i)
        printf("%u%c", a[i], i + 1 == n ? '\n' : ' ');
    return EXIT_SUCCESS;
}
