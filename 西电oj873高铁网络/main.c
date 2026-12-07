#include <stdio.h>

enum { MAX_CITIES = 999 };
static int parent[MAX_CITIES + 1];
static int size[MAX_CITIES + 1];

static int find_root(int city)
{
    while (city != parent[city]) {
        parent[city] = parent[parent[city]];
        city = parent[city];
    }
    return city;
}

int main(void)
{
    int cities, tracks;
    if (scanf("%d%d", &cities, &tracks) != 2) {
        return 0;
    }

    for (int city = 1; city <= cities; ++city) {
        parent[city] = city;
        size[city] = 1;
    }

    int components = cities;
    for (int i = 0; i < tracks; ++i) {
        int from, to;
        scanf("%d%d", &from, &to);
        int a = find_root(from);
        int b = find_root(to);
        if (a == b) {
            continue;
        }
        if (size[a] < size[b]) {
            int temp = a;
            a = b;
            b = temp;
        }
        parent[b] = a;
        size[a] += size[b];
        --components;
    }

    printf("%d\n", components - 1);
    return 0;
}
