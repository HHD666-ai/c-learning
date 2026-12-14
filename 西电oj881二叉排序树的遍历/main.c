#include <stdio.h>

enum { MAX_NODES = 100 };
typedef struct {
    int key, left, right;
} Node;
static Node nodes[MAX_NODES + 1];

enum Order { PREORDER, INORDER, POSTORDER };

static void traverse(int node, enum Order order)
{
    if (node == 0) {
        return;
    }
    if (order == PREORDER) {
        printf("%d ", nodes[node].key);
    }
    traverse(nodes[node].left, order);
    if (order == INORDER) {
        printf("%d ", nodes[node].key);
    }
    traverse(nodes[node].right, order);
    if (order == POSTORDER) {
        printf("%d ", nodes[node].key);
    }
}

int main(void)
{
    int n;
    if (scanf("%d", &n) != 1) {
        return 0;
    }

    int root = 0, count = 0;
    for (int i = 0; i < n; ++i) {
        int key;
        scanf("%d", &key);
        int *link = &root;
        while (*link != 0 && nodes[*link].key != key) {
            Node *node = &nodes[*link];
            link = key < node->key ? &node->left : &node->right;
        }
        if (*link == 0) {
            *link = ++count;
            nodes[count].key = key;
        }
    }

    traverse(root, PREORDER);
    putchar('\n');
    traverse(root, INORDER);
    putchar('\n');
    traverse(root, POSTORDER);
    putchar('\n');
    return 0;
}
