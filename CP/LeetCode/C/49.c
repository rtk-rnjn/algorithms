#include <assert.h>
#include <stdlib.h>
#include <string.h>

static int compareCharacters(const void *left, const void *right)
{
    return *(const char *)left - *(const char *)right;
}

char ***groupAnagrams(char **words, int wordsSize, int *returnSize, int **returnColumnSizes)
{
    char ***groups = (char ***)calloc((size_t)wordsSize, sizeof(char **));
    char **keys = (char **)calloc((size_t)wordsSize, sizeof(char *));
    int *columnSizes = (int *)calloc((size_t)wordsSize, sizeof(int));
    int groupCount = 0;
    for (int i = 0; i < wordsSize; i++)
    {
        size_t length = strlen(words[i]);
        char *key = (char *)malloc(length + 1);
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
            groups[group] = (char **)malloc((size_t)wordsSize * sizeof(char *));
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

int main(void)
{
    char eat[] = "eat";
    char tea[] = "tea";
    char tan[] = "tan";
    char ate[] = "ate";
    char nat[] = "nat";
    char bat[] = "bat";
    char *words[] = {eat, tea, tan, ate, nat, bat};
    int groupCount = 0;
    int *columnSizes = NULL;
    char ***groups = groupAnagrams(words, 6, &groupCount, &columnSizes);
    assert(groupCount == 3);
    int wordCount = 0;
    for (int group = 0; group < groupCount; group++)
    {
        wordCount += columnSizes[group];
        free(groups[group]);
    }
    assert(wordCount == 6);
    free(groups);
    free(columnSizes);
    return 0;
}
