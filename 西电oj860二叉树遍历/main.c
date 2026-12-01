#include <stdio.h>
#include <string.h>

static void print_postorder(const char *preorder, const char *inorder,
                            size_t count)
{
    if (count == 0) {
        return;
    }

    char root = preorder[0];
    size_t left_count = 0;
    while (left_count < count && inorder[left_count] != root) {
        ++left_count;
    }
    if (left_count == count) {
        return;
    }

    print_postorder(preorder + 1, inorder, left_count);
    print_postorder(preorder + 1 + left_count, inorder + 1 + left_count,
                    count - left_count - 1);
    putchar(root);
}

int main(void)
{
    char preorder[27];
    char inorder[27];

    if (scanf("%26s%26s", preorder, inorder) == 2) {
        print_postorder(preorder, inorder, strlen(inorder));
        putchar('\n');
    }
    return 0;
}
