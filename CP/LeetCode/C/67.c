// 67. Add Binary

#include <assert.h>
#include <stdlib.h>
#include <string.h>

char *addBinary(char *a, char *b)
{
    int i = (int)strlen(a) - 1;
    int j = (int)strlen(b) - 1;
    int carry = 0;
    int capacity = (i > j ? i : j) + 3;
    char *result = malloc((size_t)capacity);
    assert(result != NULL);
    int position = 0;
    while (i >= 0 || j >= 0 || carry != 0)
    {
        int total = carry;
        if (i >= 0)
        {
            total += a[i--] - '0';
        }
        if (j >= 0)
        {
            total += b[j--] - '0';
        }
        result[position++] = (char)('0' + (total % 2));
        carry = total / 2;
    }
    for (int left = 0, right = position - 1; left < right; left++, right--)
    {
        char temp = result[left];
        result[left] = result[right];
        result[right] = temp;
    }
    result[position] = '\0';
    return result;
}

int main(void)
{
    char *result = addBinary("11", "1");
    assert(strcmp(result, "100") == 0);
    free(result);
    return 0;
}
