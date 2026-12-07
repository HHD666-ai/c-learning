#ifdef __MINGW32__
#define __USE_MINGW_ANSI_STDIO 1
#endif
#include <stdio.h>

enum { MAX_VERTICES = 100 };
static int duration[MAX_VERTICES][MAX_VERTICES];
static int indegree[MAX_VERTICES];
static long long earliest[MAX_VERTICES];

int main(void)
{
    int n;
    if (scanf("%d", &n) != 1) {
        return 0;
    }

    for (int from = 0; from < n; ++from) {
        for (int to = 0; to < n; ++to) {
            scanf("%d", &duration[from][to]);
            if (duration[from][to] > 0) {
                ++indegree[to];
            }
        }
    }

    int queue[MAX_VERTICES];
    int front = 0, back = 0;
    for (int v = 0; v < n; ++v) {
        if (indegree[v] == 0) {
            queue[back++] = v;
        }
        earliest[v] = -1;
    }

    earliest[0] = 0;
    while (front < back) {
        int from = queue[front++];
        for (int to = 0; to < n; ++to) {
            int weight = duration[from][to];
            if (weight == 0) {
                continue;
            }
            if (earliest[from] >= 0 && earliest[from] + weight > earliest[to]) {
                earliest[to] = earliest[from] + weight;
            }
            if (--indegree[to] == 0) {
                queue[back++] = to;
            }
        }
    }

    if (back == n) {
        printf("%lld\n", earliest[n - 1]);
    } else {
        puts("NO");
    }
    return 0;
}
