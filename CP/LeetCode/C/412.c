#include <assert.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

char **fizzBuzz(int limit, int *returnSize)
{
    *returnSize = limit;
    char **result = (char **)malloc((size_t)limit * sizeof(char *));
    for (int value = 1; value <= limit; value++)
    {
        result[value - 1] = (char *)malloc(12);
        if (value % 15 == 0)
        {
            strcpy(result[value - 1], "FizzBuzz");
        }
        else if (value % 3 == 0)
        {
            strcpy(result[value - 1], "Fizz");
        }
        else if (value % 5 == 0)
        {
            strcpy(result[value - 1], "Buzz");
        }
        else
        {
            snprintf(result[value - 1], 12, "%d", value);
        }
    }
    return result;
}

int main(void)
{
    int returnSize = 0;
    char **values = fizzBuzz(15, &returnSize);
    assert(returnSize == 15);
    assert(strcmp(values[2], "Fizz") == 0);
    assert(strcmp(values[4], "Buzz") == 0);
    assert(strcmp(values[14], "FizzBuzz") == 0);
    for (int i = 0; i < returnSize; i++)
    {
        free(values[i]);
    }
    free(values);
    return 0;
}
