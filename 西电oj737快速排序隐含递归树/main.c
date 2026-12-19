#include <stdio.h>
#include <stdlib.h>

static int partition(int *keys, int count)
{
    int left = 0;
    int right = count - 1;
    int pivot = keys[0];

    while (left < right) {
        while (left < right && keys[right] >= pivot) {
            --right;
        }
        keys[left] = keys[right];
        while (left < right && keys[left] <= pivot) {
            ++left;
        }
        keys[right] = keys[left];
    }
    keys[left] = pivot;
    return left;
}

static void postorder(int *keys, int count, int *output)
{
    while (count > 1) {
        int left = partition(keys, count);
        int right = count - left - 1;

        /* 后序序列依次存放左子树、右子树和当前枢轴。 */
        output[count - 1] = keys[left];

        /* 只递归较短的一侧，避免有序输入导致递归过深。 */
        if (left < right) {
            postorder(keys, left, output);
            keys += left + 1;
            output += left;
            count = right;
        } else {
            postorder(keys + left + 1, right, output + left);
            count = left;
        }
    }
    if (count == 1) {
        output[0] = keys[0];
    }
}

int main(void)
{
    int n;
    if (scanf("%d", &n) != 1 || n <= 0) {
        return 0;
    }

    int *keys = (int *)malloc((size_t)n * sizeof(int));
    int *output = (int *)malloc((size_t)n * sizeof(int));
    if (keys == NULL || output == NULL) {
        free(keys);
        free(output);
        return 0;
    }

    for (int i = 0; i < n; ++i) {
        scanf("%d", &keys[i]);
    }
    postorder(keys, n, output);
    for (int i = 0; i < n; ++i) {
        printf("%s%d", i == 0 ? "" : " ", output[i]);
    }
    putchar('\n');

    free(output);
    free(keys);
    return 0;
}
