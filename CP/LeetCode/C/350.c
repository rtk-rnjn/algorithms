#include <stdbool.h>
#include <stdlib.h>

int *intersect(int *first, int firstSize, int *second, int secondSize, int *returnSize)
{
    int capacity = firstSize < secondSize ? firstSize : secondSize;
    int *result = malloc((size_t)capacity * sizeof(int));
    bool *used = calloc((size_t)firstSize, sizeof(bool));
    *returnSize = 0;
    for (int i = 0; i < secondSize; i++)
    {
        for (int j = 0; j < firstSize; j++)
        {
            if (!used[j] && second[i] == first[j])
            {
                used[j] = true;
                result[(*returnSize)++] = second[i];
                break;
            }
        }
    }
    free(used);
    return result;
}
