#include <stdio.h>

enum { MAX_NODES = 100000 };
typedef struct {
    int value, left, right;
} Node;
static Node nodes[MAX_NODES + 1];
static int stack[MAX_NODES];

static int is_bst(int node)
{
    int depth = 0;
    int previous = 0;
    int has_previous = 0;

    /* A BST's inorder traversal is strictly increasing. */
    while (node != 0 || depth != 0) {
        while (node != 0) {
            stack[depth++] = node;
            node = nodes[node].left;
        }
        node = stack[--depth];
        int value = nodes[node].value;
        if (has_previous && value <= previous) {
            return 0;
        }
        previous = value;
        has_previous = 1;
        node = nodes[node].right;
    }
    return 1;
}

int main(void)
{
    int n, root;
    if (scanf("%d%d", &n, &root) != 2) {
        return 0;
    }
    for (int i = 1; i <= n; ++i) {
        scanf("%d%d%d", &nodes[i].value, &nodes[i].left, &nodes[i].right);
    }
    puts(is_bst(root) ? "true" : "false");
    return 0;
}
