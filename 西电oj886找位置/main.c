#include <limits.h>
#include <stdio.h>

enum { MAX_LENGTH = 100 };

int main(void)
{
    char text[MAX_LENGTH + 1];
    while (scanf("%100s", text) == 1) {
        int counts[UCHAR_MAX + 1] = {0};
        for (int i = 0; text[i] != '\0'; ++i) {
            ++counts[(unsigned char)text[i]];
        }

        for (int i = 0; text[i] != '\0'; ++i) {
            unsigned char key = (unsigned char)text[i];
            if (counts[key] < 2) {
                continue;
            }
            printf("%c:%d", key, i);
            for (int j = i + 1; text[j] != '\0'; ++j) {
                if ((unsigned char)text[j] == key) {
                    printf(",%c:%d", key, j);
                }
            }
            putchar('\n');
            counts[key] = 0;
        }
    }
    return 0;
}
