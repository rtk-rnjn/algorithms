#include <assert.h>
#include <stdbool.h>
#include <stdlib.h>

int *intersect(int *first, int firstSize, int *second, int secondSize, int *returnSize)
{
    int capacity = firstSize < secondSize ? firstSize : secondSize;
    int *result = (int *)malloc((size_t)capacity * sizeof(int));
    bool *used = (bool *)calloc((size_t)firstSize, sizeof(bool));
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

int main(void)
{
    int first[] = {1, 2, 2, 1};
    int second[] = {2, 2};
    int returnSize = 0;
    int *result = intersect(first, 4, second, 2, &returnSize);
    assert(returnSize == 2);
    assert(result[0] == 2 && result[1] == 2);
    free(result);
    return 0;
}
