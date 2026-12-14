#include <stdio.h>
#include <stdlib.h>

enum { MAX_VALUES = 100 };

static int compare(const void *a, const void *b)
{
    int x = *(const int *)a;
    int y = *(const int *)b;
    return (x > y) - (x < y);
}

static int sort_unique(int *values, int n)
{
    qsort(values, n, sizeof(*values), compare);
    int count = 0;
    for (int i = 0; i < n; ++i) {
        if (count == 0 || values[i] != values[count - 1]) {
            values[count++] = values[i];
        }
    }
    return count;
}

int main(void)
{
    int cases;
    if (scanf("%d", &cases) != 1) {
        return 0;
    }

    for (int test = 0; test < cases; ++test) {
        int n;
        int values[MAX_VALUES], groups[MAX_VALUES];
        int unique_values[MAX_VALUES], unique_groups[MAX_VALUES];
        scanf("%d", &n);
        for (int i = 0; i < n; ++i) {
            scanf("%d", &values[i]);
            unique_values[i] = values[i];
        }
        for (int i = 0; i < n; ++i) {
            scanf("%d", &groups[i]);
            unique_groups[i] = groups[i];
        }
        int value_count = sort_unique(unique_values, n);
        int group_count = sort_unique(unique_groups, n);

        for (int group = 0; group < group_count; ++group) {
            int frequency[MAX_VALUES] = {0};
            for (int i = 0; i < n; ++i) {
                if (groups[i] == unique_groups[group]) {
                    const int *entry = (const int *)bsearch(
                        &values[i], unique_values, value_count, sizeof(int), compare);
                    ++frequency[entry - unique_values];
                }
            }
            printf("%d={", unique_groups[group]);
            for (int i = 0; i < value_count; ++i) {
                printf("%s%d=%d", i == 0 ? "" : ",", unique_values[i], frequency[i]);
            }
            puts("}");
        }
    }
    return 0;
}
