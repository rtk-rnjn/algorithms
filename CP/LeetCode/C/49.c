#include <stdlib.h>
#include <string.h>

static int compareCharacters(const void *left, const void *right)
{
    return *(const char *)left - *(const char *)right;
}

char ***groupAnagrams(char **words, int wordsSize, int *returnSize, int **returnColumnSizes)
{
    char ***groups = calloc((size_t)wordsSize, sizeof(char **));
    char **keys = calloc((size_t)wordsSize, sizeof(char *));
    int *columnSizes = calloc((size_t)wordsSize, sizeof(int));
    int groupCount = 0;
    for (int i = 0; i < wordsSize; i++)
    {
        size_t length = strlen(words[i]);
        char *key = malloc(length + 1);
        memcpy(key, words[i], length + 1);
        qsort(key, length, sizeof(char), compareCharacters);
        int group = 0;
        while (group < groupCount && strcmp(keys[group], key) != 0)
        {
            group++;
        }
        if (group == groupCount)
        {
            keys[group] = key;
            groups[group] = malloc((size_t)wordsSize * sizeof(char *));
            groupCount++;
        }
        else
        {
            free(key);
        }
        groups[group][columnSizes[group]++] = words[i];
    }
    for (int i = 0; i < groupCount; i++)
    {
        free(keys[i]);
    }
    free(keys);
    *returnSize = groupCount;
    *returnColumnSizes = columnSizes;
    return groups;
}
