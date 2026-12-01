#include <stdio.h>

enum { MAX_NODES = 1023 };

static int inorder[MAX_NODES];
static int level_rank[MAX_NODES + 1];
static int leaves[MAX_NODES];
static int preorder[MAX_NODES];
static int postorder[MAX_NODES];
static int leaf_count, pre_count, post_count;

static void traverse(int begin, int end)
{
    if (begin == end) {
        return;
    }

    /* The subtree root is its first node in level order. */
    int split = begin;
    for (int i = begin + 1; i < end; ++i) {
        if (level_rank[inorder[i]] < level_rank[inorder[split]]) {
            split = i;
        }
    }

    int root = inorder[split];
    if (end - begin == 1) {
        leaves[leaf_count++] = root;
    }
    preorder[pre_count++] = root;
    traverse(begin, split);
    traverse(split + 1, end);
    postorder[post_count++] = root;
}

static void print_sequence(const int *values, int count)
{
    for (int i = 0; i < count; ++i) {
        if (i > 0) {
            putchar(' ');
        }
        printf("%d", values[i]);
    }
    putchar('\n');
}

int main(void)
{
    int count;
    if (scanf("%d", &count) != 1) {
        return 0;
    }

    for (int rank = 0; rank < count; ++rank) {
        int node;
        scanf("%d", &node);
        level_rank[node] = rank;
    }
    for (int i = 0; i < count; ++i) {
        scanf("%d", &inorder[i]);
    }

    traverse(0, count);
    print_sequence(leaves, leaf_count);
    print_sequence(preorder, pre_count);
    print_sequence(postorder, post_count);
    return 0;
}
