#include <stdio.h>
#include <stdlib.h>
#include <string.h>

char **fizzBuzz(int limit, int *returnSize)
{
    *returnSize = limit;
    char **result = malloc((size_t)limit * sizeof(char *));
    for (int value = 1; value <= limit; value++)
    {
        result[value - 1] = malloc(9);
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
            snprintf(result[value - 1], 9, "%d", value);
        }
    }
    return result;
}
