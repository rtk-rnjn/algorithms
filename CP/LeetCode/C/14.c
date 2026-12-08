#include <assert.h>
#include <stdlib.h>
#include <string.h>

char *longestCommonPrefix(char **values, int valuesSize)
{
    if (valuesSize == 0)
    {
        return (char *)calloc(1, sizeof(char));
    }
    size_t length = strlen(values[0]);
    for (int i = 1; i < valuesSize; i++)
    {
        size_t matched = 0;
        while (matched < length && values[i][matched] != '\0' && values[0][matched] == values[i][matched])
        {
            matched++;
        }
        length = matched;
    }
    char *prefix = (char *)malloc(length + 1);
    if (prefix != NULL)
    {
        memcpy(prefix, values[0], length);
        prefix[length] = '\0';
    }
    return prefix;
}

int main(void)
{
    char flower[] = "flower";
    char flow[] = "flow";
    char flight[] = "flight";
    char *words[] = {flower, flow, flight};
    char *prefix = longestCommonPrefix(words, 3);
    assert(strcmp(prefix, "fl") == 0);
    free(prefix);
    return 0;
}
