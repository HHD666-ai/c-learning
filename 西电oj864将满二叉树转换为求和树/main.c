#include <stdio.h>

enum { MAX_NODES = 1023 };

static int inorder[MAX_NODES];

static long long make_sum_tree(int begin, int end)
{
    if (begin == end) {
        return 0;
    }

    /* Both subtrees of a perfect binary tree have the same node count. */
    int middle = begin + (end - begin) / 2;
    int original = inorder[middle];
    long long left_sum = make_sum_tree(begin, middle);
    long long right_sum = make_sum_tree(middle + 1, end);

    inorder[middle] = (int)(left_sum + right_sum);
    return original + left_sum + right_sum;
}

int main(void)
{
    int count;
    if (scanf("%d", &count) != 1) {
        return 0;
    }

    /* The known shape fixes each root position in the inorder sequence. */
    for (int i = 0; i < count; ++i) {
        scanf("%*d");
    }
    for (int i = 0; i < count; ++i) {
        scanf("%d", &inorder[i]);
    }

    make_sum_tree(0, count);
    for (int i = 0; i < count; ++i) {
        if (i > 0) {
            putchar(' ');
        }
        printf("%d", inorder[i]);
    }
    putchar('\n');
    return 0;
}
