#include <stdio.h>

enum { MAX_VERTICES = 100 };

static int has_cycle(int n)
{
    unsigned char adjacent[MAX_VERTICES][MAX_VERTICES];
    int indegree[MAX_VERTICES] = {0};

    for (int from = 0; from < n; ++from) {
        for (int to = 0; to < n; ++to) {
            int edge;
            scanf("%d", &edge);
            adjacent[from][to] = edge != 0;
            indegree[to] += adjacent[from][to];
        }
    }

    int queue[MAX_VERTICES];
    int front = 0, back = 0;
    for (int v = 0; v < n; ++v) {
        if (indegree[v] == 0) {
            queue[back++] = v;
        }
    }

    while (front < back) {
        int from = queue[front++];
        for (int to = 0; to < n; ++to) {
            if (adjacent[from][to] && --indegree[to] == 0) {
                queue[back++] = to;
            }
        }
    }
    return back != n;
}

int main(void)
{
    int cases;
    if (scanf("%d", &cases) != 1) {
        return 0;
    }

    for (int i = 0; i < cases; ++i) {
        int n;
        scanf("%d", &n);
        putchar(has_cycle(n) ? '1' : '0');
    }
    putchar('\n');
    return 0;
}
