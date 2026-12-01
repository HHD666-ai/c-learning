#include <stdio.h>

enum { MAX_NODES = 1000 };

int main(void)
{
    int count;
    int values[MAX_NODES + 1];

    while (scanf("%d", &count) == 1 && count != 0) {
        for (int i = 1; i <= count; ++i) {
            scanf("%d", &values[i]);
        }

        int depth;
        scanf("%d", &depth);

        int first = 1;
        for (int level = 1; level < depth && first <= count; ++level) {
            first *= 2;
        }
        if (depth < 1 || first > count) {
            puts("EMPTY");
            continue;
        }

        int end = first * 2;
        for (int i = first; i < end && i <= count; ++i) {
            if (i > first) {
                putchar(' ');
            }
            printf("%d", values[i]);
        }
        putchar('\n');
    }
    return 0;
}
