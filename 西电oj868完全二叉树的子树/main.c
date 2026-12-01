#include <stdio.h>

static int count_subtree(int root, int last)
{
    int count = 0;
    int left = root;
    int right = root;

    /* Each level of descendants occupies one contiguous range. */
    for (;;) {
        count += right - left + 1;
        if (left > last / 2) {
            break;
        }
        left *= 2;
        right = right < last / 2 ? right * 2 + 1 : last;
    }
    return count;
}

int main(void)
{
    int root, last;
    while (scanf("%d%d", &root, &last) == 2 && (root != 0 || last != 0)) {
        printf("%d\n", count_subtree(root, last));
    }
    return 0;
}
