#include <stdio.h>

enum { MAX_LENGTH = 99 };

int main(void)
{
    int length, divisor;
    if (scanf("%d%d", &length, &divisor) != 2) {
        return 0;
    }

    int values[MAX_LENGTH];
    unsigned char occupied[MAX_LENGTH] = {0};
    int count = 0;
    int key;
    while (scanf("%d", &key) == 1 && key != -1) {
        int index = key % divisor;
        if (index < 0) {
            index += divisor;
        }

        /* Keep one slot empty so every probe can stop. */
        while (occupied[index] && values[index] != key) {
            index = (index + 1) % length;
        }
        if (!occupied[index]) {
            if (count == length - 1) {
                puts("Table full");
                break;
            }
            occupied[index] = 1;
            values[index] = key;
            ++count;
        }
        printf("%d\n", index);
    }
    return 0;
}
