#include <stdio.h>

enum { MAX_INPUT = 100 };

typedef struct Node {
    char value;
    struct Node *left;
    struct Node *right;
} Node;

static Node nodes[MAX_INPUT];
static int node_count;

static Node *build_tree(const char **input)
{
    char value = **input;
    if (value == '\0' || value == '\n' || value == '\r') {
        return NULL;
    }
    ++*input;
    if (value == '#' || value == ' ') {
        return NULL;
    }

    Node *node = &nodes[node_count++];
    node->value = value;
    node->left = build_tree(input);
    node->right = build_tree(input);
    return node;
}

static void print_inorder(const Node *node)
{
    if (node == NULL) {
        return;
    }

    print_inorder(node->left);
    printf("%c ", node->value);
    print_inorder(node->right);
}

int main(void)
{
    char line[MAX_INPUT + 2];
    if (fgets(line, sizeof line, stdin) != NULL) {
        const char *input = line;
        print_inorder(build_tree(&input));
        putchar('\n');
    }
    return 0;
}
