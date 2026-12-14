#include <stdio.h>

enum { MAX_NODES = 100 };
typedef struct {
    int key, left, right;
} Node;
static Node nodes[MAX_NODES + 1];

int main(void)
{
    int n;
    if (scanf("%d", &n) != 1) {
        return 0;
    }

    int root = 0;
    for (int i = 1; i <= n; ++i) {
        scanf("%d", &nodes[i].key);
        int *link = &root;
        int parent = 0;
        while (*link != 0) {
            parent = *link;
            Node *node = &nodes[parent];
            link = nodes[i].key < node->key ? &node->left : &node->right;
        }
        *link = i;
        printf("%d\n", parent == 0 ? -1 : nodes[parent].key);
    }
    return 0;
}
