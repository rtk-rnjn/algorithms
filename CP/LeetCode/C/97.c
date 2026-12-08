#include <assert.h>
#include <stdbool.h>
#include <stdlib.h>
#include <string.h>

bool isInterleave(char *first, char *second, char *target)
{
    size_t firstLength = strlen(first);
    size_t secondLength = strlen(second);
    if (firstLength + secondLength != strlen(target))
    {
        return false;
    }
    bool *possible = (bool *)calloc(secondLength + 1, sizeof(bool));
    possible[0] = true;
    for (size_t column = 1; column <= secondLength; column++)
    {
        possible[column] = possible[column - 1] && second[column - 1] == target[column - 1];
    }
    for (size_t row = 1; row <= firstLength; row++)
    {
        possible[0] = possible[0] && first[row - 1] == target[row - 1];
        for (size_t column = 1; column <= secondLength; column++)
        {
            size_t index = row + column - 1;
            possible[column] = (possible[column] && first[row - 1] == target[index])
                || (possible[column - 1] && second[column - 1] == target[index]);
        }
    }
    bool result = possible[secondLength];
    free(possible);
    return result;
}

int main(void)
{
    char first[] = "aabcc";
    char second[] = "dbbca";
    char valid[] = "aadbbcbcac";
    char invalid[] = "aadbbbaccc";
    char empty[] = "";
    assert(isInterleave(first, second, valid));
    assert(!isInterleave(first, second, invalid));
    assert(isInterleave(empty, empty, empty));
    return 0;
}
