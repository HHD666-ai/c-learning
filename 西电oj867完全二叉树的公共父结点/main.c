#include <stdio.h>

int main(void)
{
    int x, y;
    while (scanf("%d%d", &x, &y) == 2 && (x != 0 || y != 0)) {
        /* An ancestor always has a smaller label than its descendants. */
        while (x != y) {
            if (x > y) {
                x /= 2;
            } else {
                y /= 2;
            }
        }
        printf("%d\n", x);
    }
    return 0;
}
