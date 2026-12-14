// 66. Plus One

#include <assert.h>
#include <stdlib.h>

int *plusOne(int *digits, int digits_size, int *return_size)
{
    for (int i = digits_size - 1; i >= 0; i--)
    {
        if (digits[i] < 9)
        {
            digits[i]++;
            *return_size = digits_size;
            return digits;
        }
        digits[i] = 0;
    }
    int *result = malloc((size_t)(digits_size + 1) * sizeof(int));
    assert(result != NULL);
    result[0] = 1;
    for (int i = 1; i <= digits_size; i++)
    {
        result[i] = 0;
    }
    *return_size = digits_size + 1;
    return result;
}

int main(void)
{
    int digits[] = {9, 9};
    int return_size = 0;
    int *result = plusOne(digits, 2, &return_size);
    assert(return_size == 3);
    assert(result[0] == 1 && result[1] == 0 && result[2] == 0);
    free(result);
    return 0;
}
