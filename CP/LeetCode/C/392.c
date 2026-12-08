#include <stdbool.h>
#include <string.h>

bool isSubsequence(char *source, char *target)
{
    size_t sourceIndex = 0;
    size_t sourceLength = strlen(source);
    for (size_t i = 0; target[i] != '\0' && sourceIndex < sourceLength; i++)
    {
        if (source[sourceIndex] == target[i])
        {
            sourceIndex++;
        }
    }
    return sourceIndex == sourceLength;
}
