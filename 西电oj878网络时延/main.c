#include <stdio.h>

enum { MAX_VERTICES = 20, INF = 1000000 };
static int weight[MAX_VERTICES + 1][MAX_VERTICES + 1];

int main(void)
{
    int edges, nodes, source;
    if (scanf("%d%d%d", &edges, &nodes, &source) != 3) {
        return 0;
    }

    for (int from = 1; from <= nodes; ++from) {
        for (int to = 1; to <= nodes; ++to) {
            weight[from][to] = INF;
        }
    }
    for (int i = 0; i < edges; ++i) {
        int from, to, time;
        scanf("%d%d%d", &from, &to, &time);
        if (time < weight[from][to]) {
            weight[from][to] = time;
        }
    }

    int distance[MAX_VERTICES + 1];
    unsigned char settled[MAX_VERTICES + 1] = {0};
    for (int v = 1; v <= nodes; ++v) {
        distance[v] = INF;
    }
    distance[source] = 0;

    /* Dijkstra fixes shortest distances in nondecreasing order. */
    int delay = 0;
    for (int i = 0; i < nodes; ++i) {
        int best = 0;
        for (int v = 1; v <= nodes; ++v) {
            if (!settled[v] && distance[v] < INF &&
                (best == 0 || distance[v] < distance[best])) {
                best = v;
            }
        }
        if (best == 0) {
            puts("-1");
            return 0;
        }

        settled[best] = 1;
        delay = distance[best];
        for (int to = 1; to <= nodes; ++to) {
            int candidate = delay + weight[best][to];
            if (!settled[to] && candidate < distance[to]) {
                distance[to] = candidate;
            }
        }
    }

    printf("%d\n", delay);
    return 0;
}
