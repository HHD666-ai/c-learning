#include <stdio.h>
#include <string.h>

enum { DIGITS = 10, MAX_SEQUENCE = 9, POSITIONS = 1 << MAX_SEQUENCE };

static void build(const char *sequence, char *tree)
{
    for (const char *digit = sequence; *digit != '\0'; ++digit) {
        int node = 1;
        while (tree[node] != '\0') {
            node = 2 * node + (*digit > tree[node]);
        }
        tree[node] = *digit;
    }
}

int main(void)
{
    int checks;
    while (scanf("%d", &checks) == 1 && checks != 0) {
        char sequence[DIGITS];
        char reference[POSITIONS] = {0};
        scanf("%9s", sequence);
        build(sequence, reference);

        for (int i = 0; i < checks; ++i) {
            char candidate[POSITIONS] = {0};
            scanf("%9s", sequence);
            build(sequence, candidate);
            puts(memcmp(reference, candidate, sizeof(reference)) == 0 ? "YES" : "NO");
        }
    }
    return 0;
}
