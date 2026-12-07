#ifdef __MINGW32__
#define __USE_MINGW_ANSI_STDIO 1
#endif
#include <limits.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>

enum { NO_EDGE = 10000 };
static const long long INF = LLONG_MAX / 4;

static void floyd(int n, long long *distance, int *next)
{
    for (int via = 0; via < n; ++via) {
        size_t via_row = (size_t)via * n;
        for (int from = 0; from < n; ++from) {
            size_t row = (size_t)from * n;
            long long prefix = distance[row + via];
            if (prefix == INF) {
                continue;
            }
            for (int to = 0; to < n; ++to) {
                long long suffix = distance[via_row + to];
                if (suffix != INF && prefix + suffix < distance[row + to]) {
                    distance[row + to] = prefix + suffix;
                    next[row + to] = next[row + via];
                }
            }
        }
    }
}

int main(void)
{
    int n;
    if (scanf("%d", &n) != 1 || n <= 0 ||
        (size_t)n > SIZE_MAX / sizeof(long long) / (size_t)n) {
        return 0;
    }

    size_t entries = (size_t)n * n;
    long long *distance = (long long *)malloc(entries * sizeof(*distance));
    int *next = (int *)malloc(entries * sizeof(*next));
    if (distance == NULL || next == NULL) {
        free(distance);
        free(next);
        return 0;
    }

    for (int from = 0; from < n; ++from) {
        for (int to = 0; to < n; ++to) {
            int weight;
            scanf("%d", &weight);
            size_t index = (size_t)from * n + to;
            if (from == to) {
                distance[index] = 0;
                next[index] = to;
            } else {
                distance[index] = weight == NO_EDGE ? INF : weight;
                next[index] = weight == NO_EDGE ? -1 : to;
            }
        }
    }
    floyd(n, distance, next);

    int from, to;
    while (scanf("%d%d", &from, &to) == 2 && (from != -1 || to != -1)) {
        size_t index = (size_t)from * n + to;
        if (next[index] == -1) {
            puts("NO");
            continue;
        }

        printf("%lld\n%d", distance[index], from);
        while (from != to) {
            from = next[(size_t)from * n + to];
            printf(" %d", from);
        }
        putchar('\n');
    }

    free(next);
    free(distance);
    return 0;
}
