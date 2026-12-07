#include <stdio.h>

enum { MAX_VERTICES = 99 };
static unsigned char adjacent[MAX_VERTICES][MAX_VERTICES];
static unsigned char visited[MAX_VERTICES];
static int printed;

static void dfs(int from, int n)
{
    visited[from] = 1;
    printf("%s%d", printed ? " " : "", from + 1);
    printed = 1;

    for (int to = 0; to < n; ++to) {
        if (adjacent[from][to] && !visited[to]) {
            dfs(to, n);
        }
    }
}

int main(void)
{
    int n;
    if (scanf("%d", &n) != 1) {
        return 0;
    }
    for (int from = 0; from < n; ++from) {
        for (int to = 0; to < n; ++to) {
            int edge;
            scanf("%d", &edge);
            adjacent[from][to] = edge != 0;
        }
    }

    int components = 0;
    for (int start = 0; start < n; ++start) {
        if (!visited[start]) {
            ++components;
            dfs(start, n);
        }
    }
    printf("\n%d\n", components);
    return 0;
}
