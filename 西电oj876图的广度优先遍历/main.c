#include <stdio.h>

enum { MAX_VERTICES = 99 };
static unsigned char adjacent[MAX_VERTICES][MAX_VERTICES];
static unsigned char visited[MAX_VERTICES];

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

    int queue[MAX_VERTICES];
    int front = 0, back = 0;
    int components = 0;
    for (int start = 0; start < n; ++start) {
        if (visited[start]) {
            continue;
        }
        ++components;
        visited[start] = 1;
        queue[back++] = start;
        while (front < back) {
            int from = queue[front++];
            printf("%s%d", front == 1 ? "" : " ", from + 1);
            for (int to = 0; to < n; ++to) {
                if (adjacent[from][to] && !visited[to]) {
                    visited[to] = 1;
                    queue[back++] = to;
                }
            }
        }
    }

    printf("\n%d\n", components);
    return 0;
}
